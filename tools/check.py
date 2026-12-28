#!/usr/bin/env python3
"""Runs on this computer what GitHub runs for every pull request (.github/workflows/check.yml).

    python3 tools/check.py                    everything; what needs a tool that is not there is named
    python3 tools/check.py tests drawings     only these parts
    python3 tools/check.py tests 2/4          the second of four shares of the tests, as GitHub runs them side by side

What it builds goes to build/check/. It needs CMake, Ninja, zlib and a C++20 compiler, and the page with the living eye
needs Emscripten. All of it takes about ten minutes on a computer with twelve cores, and half of that without the
firmware.

It uses all cores. With CHECK_JOBS=3 in the environment, no build and no run of the tests has more than 3 jobs at a time.
"""

from concurrent.futures import as_completed, ThreadPoolExecutor
import json
import os
from pathlib import Path
import re
import shutil
import subprocess
import sys
import xml.etree.ElementTree as xml

from compare_objects import sections
import test_shares

ROOT = Path(__file__).resolve().parents[1]
OUT = ROOT / "build/check"
TESTS = OUT / "tests"
SHARES = OUT / "shares"  # What each share of the tests has run.
FIRMWARE = OUT / "firmware"
SOAKS = range(1, 7)  # The long tests of main/apps/app_eyes/soak.h.
LARGEST = "../../../../tests/packs/largest"
PACKS = ROOT / "main/apps/app_eyes/packs"
WATCH = "uchiha"  # The pack of the watch as it comes.

SHARE = []  # Which share of the tests, and of how many: from the command line.

JOBS = os.environ.get("CHECK_JOBS", "")
if JOBS:
    if not re.fullmatch(r"[1-9][0-9]*", JOBS):
        sys.exit(f"CHECK_JOBS is a number of jobs, 1 or more, and not {JOBS!r}.")
    # What `cmake --build` reads, and what idf.py reads: it starts Ninja itself. Ninja knows no such variable.
    os.environ.update(CMAKE_BUILD_PARALLEL_LEVEL=JOBS, IDF_PY_BUILD_JOBS=JOBS)


def run(*command, **more):
    print("+", *command, flush=True)
    subprocess.run([str(part) for part in command], cwd=ROOT, check=True, **more)


def side_by_side(*commands):
    """Runs commands that do not depend on each other, the longest first in the list. Each one's lines come together when it is
    done. All of them run to their end, also after a fault."""
    wrong = []
    with ThreadPoolExecutor(int(JOBS or os.cpu_count() or 4)) as pool:
        runs = {pool.submit(subprocess.run, [str(part) for part in command], cwd=ROOT, text=True, encoding="utf-8",
                            errors="replace", stdout=subprocess.PIPE, stderr=subprocess.STDOUT): command for command in commands}
        for one in as_completed(runs):
            print("+", *runs[one], flush=True)
            print(one.result().stdout, end="", flush=True)
            if one.result().returncode:
                wrong.append(" ".join(map(str, runs[one])))
    if wrong:
        sys.exit("\n".join(["Failed:", *wrong]))


def configure_tests():
    # ESP-IDF brings a CMake of its own, and one does not find zlib with what the other has noted here.
    (TESTS / "CMakeCache.txt").unlink(missing_ok=True)
    test_shares.ask(TESTS)
    run("cmake", "-S", "tests", "-B", TESTS, "-G", "Ninja")


def shares_of_tests(count):
    """The names of the tests and of the programs of each share. Those of the sheets are all in the first one."""
    return test_shares.shares(TESTS, count, list(sheet_programs().values()))


def tests():
    """The tests: with the default choice, and with every part that waits. They need no component."""
    configure_tests()
    build, ctest = [], []
    if SHARE:
        number, count = SHARE
        names, programs = shares_of_tests(count)[number - 1]
        build = ["--target", *programs]
        ctest = ["-R", f"^({'|'.join(map(re.escape, names))})$"]
    run("cmake", "--build", TESTS, *build)
    result = TESTS / "result.xml"
    result.unlink(missing_ok=True)
    run("ctest", "--test-dir", TESTS, "-j", JOBS or str(os.cpu_count() or 4), "--output-on-failure", "--output-junit", result,
        *ctest)
    if SHARE:
        ran = [test.get("name") for test in xml.parse(result).iter("testcase") if test.get("status") == "run"]
        SHARES.mkdir(parents=True, exist_ok=True)
        (SHARES / f"{number}-of-{count}.json").write_text(json.dumps({"tests": ran, "programs": programs}), encoding="utf-8")
    # What a test has to say to the maker of a pack is no failure, and ctest shows nothing of a test that has passed.
    test = ""
    for line in (TESTS / "Testing/Temporary/LastTest.log").read_text(encoding="utf-8", errors="replace").splitlines():
        if named := re.fullmatch(r"\d+/\d+ Test: (\S+)", line):
            test = named[1]
        elif line.startswith("NOTICE: "):
            print(f"{test}: {line.removeprefix('NOTICE: ')}", flush=True)


def sum_of_shares():
    """The shares that have run, `tests 1/4` and so on, are all tests: each of them has run once, and no program is left out."""
    files = sorted(SHARES.glob("*.json"))
    counts = {file.stem.split("-of-")[1] for file in files}
    if len(counts) != 1 or len(files) != int(*counts):
        sys.exit(f"{SHARES} has not one file for each share, but: {', '.join(file.name for file in files) or 'none'}. "
                 "A share that has failed leaves none.")
    configure_tests()
    listed = [test_shares.all_tests(TESTS), [name for name, _, _ in test_shares.programs(TESTS)[0].values()]]
    for kind, whole in zip(("tests", "programs"), listed):
        done = [name for file in files for name in json.loads(file.read_text(encoding="utf-8"))[kind]]
        if sorted(done) != sorted(whole):
            twice = sorted({name for name in done if done.count(name) > 1})
            sys.exit(f"The shares are not all {kind}. In none: {', '.join(sorted(set(whole) - set(done))) or '-'}. "
                     f"In two: {', '.join(twice) or '-'}. Not in the list: {', '.join(sorted(set(done) - set(whole))) or '-'}.")
        print(f"The {len(files)} shares have all {len(whole)} {kind}, each one once.", flush=True)


def sheet_programs():
    """The program that writes the sheet of each pack."""
    return {pack: "eye_sheet" if pack == WATCH else f"eye_sheet_pack_{pack}"
            for pack in sorted(file.parent.name for file in PACKS.glob("*/pack.h"))}


def sheets():
    """Every eye has a character and a style that somebody has chosen for it: see tests/eye_sheet.cpp."""
    configure_tests()
    programs = sheet_programs()
    run("cmake", "--build", TESTS, "--target", *programs.values())
    refused, files = [], {}
    for pack, program in programs.items():
        command = [TESTS / "eyes_preview" / program]
        found = subprocess.run([*command, "found"], stdout=subprocess.PIPE, text=True, encoding="utf-8")
        print(found.stdout, flush=True)
        if found.returncode not in (0, 1):
            sys.exit(f"{program} ended with {found.returncode}.")
        if found.returncode:
            refused.append(pack)
        numbers = subprocess.run([*command, "numbers"], check=True, stdout=subprocess.PIPE, text=True, encoding="utf-8")
        for line in numbers.stdout.splitlines():
            file, _, of_file = line.partition(" ")
            files.setdefault(of_file, {}).setdefault(file, pack)
    # A character that is the same in two packs is one file, which both name.
    for same in files.values():
        if len(same) > 1:
            print("refused: " + " and ".join(f"{file} (of {pack})" for file, pack in same.items())
                  + " are the same in every number and have the same effects. Keep one of the files, and name it in both packs.")
            refused += [pack for pack in same.values() if pack not in refused]
    if refused:
        sys.exit("Not finished: " + ", ".join(refused) + ". The lines that begin with refused: say what to write.")


def previews():
    """What needs the component mooncake-ui: the preview that writes PNG files."""
    run(sys.executable, "fetch_repos.py", "mooncake-ui")
    configure_tests()
    run("cmake", "--build", TESTS, "--target", "eyes_preview", "gaze_preview")  # `tests` has built the others.
    run(TESTS / "eyes_preview/eyes_preview", OUT / "pictures")
    run(TESTS / "eyes_preview/eyes_preview", OUT / "pictures/itachi", "itachi")
    film = OUT / "pictures/poses.rgb"
    run(TESTS / "eyes_preview/gaze_preview", "poses", film, "itachi", stdout=subprocess.DEVNULL)
    run(sys.executable, "tools/eyes_preview/sheet.py", OUT / "pictures/poses.png", film)


def commands(page):
    """The blocks of commands of a page, without what is said beside them."""
    blocks = re.findall(r"```bash\n(.*?)```", (ROOT / page).read_text(encoding="utf-8"), re.S)
    return [[line.split(" #")[0].rstrip() for line in block.splitlines()] for block in blocks]


def contributors(page):
    """The people that a README lists, by their names on GitHub. A row whose picture and link name two is none of them."""
    return re.findall(r'^\| <img src="https://github\.com/([\w-]+)\.png[^|]*> \[\1\]\(https://github\.com/\1\) \|',
                      (ROOT / page).read_text(encoding="utf-8"), re.M)


def readme():
    """The READMEs list the eyes that the packs have, and the same contributors in the same order. The pages give the
    same commands in each language, and those of docs/PREVIEW.md draw the eyes in a copy of the repository without a
    component."""
    for page in ("README", "docs/FLASH"):
        for other in (f"{page}.zh-CN.md", f"{page}.ja.md"):
            if commands(f"{page}.md") != commands(other):
                sys.exit(f"{page}.md and {other} do not give the same commands.")
    people = contributors("README.md")
    for other in ("README.zh-CN.md", "README.ja.md"):
        if not people or contributors(other) != people:
            sys.exit(f"README.md lists the contributors {', '.join(people) or '(none)'}, and {other} lists "
                     f"{', '.join(contributors(other)) or '(none)'}.")
    run(sys.executable, "tools/readme_media/eye_list.py", "--check")
    found = [block for block in commands("docs/PREVIEW.md") if any("eyes_preview" in line for line in block)]
    if len(found) != 1:
        sys.exit(f"docs/PREVIEW.md has {len(found)} blocks of commands with eyes_preview, and not one.")
    copy = OUT / "readme"
    shutil.rmtree(copy, ignore_errors=True)
    files = subprocess.run(["git", "ls-files", "-z", "--cached", "--others", "--exclude-standard"], cwd=ROOT, check=True,
                           stdout=subprocess.PIPE).stdout.decode().split("\0")
    for file in filter(None, files):
        if (ROOT / file).is_file():  # Not one that is deleted, but not yet in a commit.
            (copy / file).parent.mkdir(parents=True, exist_ok=True)
            shutil.copy(ROOT / file, copy / file)
    for line in found[0]:
        print("+", line, flush=True)
        subprocess.run(line, shell=True, cwd=copy, check=True)
    if not list((copy / "build").glob("*/out/eye-*.png")):
        sys.exit("The commands of docs/PREVIEW.md draw no eye.")


# The packs that have a profile of every eye: a new eye of theirs needs one too. The others get theirs one by one.
PROFILED = ("byakugan", "espada", "gaara", "grandline", "hollow", "orochimaru", "uchiha")


def folders():
    """The engine of the eye knows nothing of its content, every link of the pages leads somewhere, and the tool that
    compares two builds finds the objects that belong together. The one that counts the fast memory counts what a watch has
    said. The packs of PROFILED say who each of their eyes is. What the guide suggests for a character can be said, and
    the eyes that it names do it."""
    run(sys.executable, "tests/folders_test.py")
    run(sys.executable, "tests/profiles_test.py", *PROFILED)
    run(sys.executable, "tests/links_test.py")
    run(sys.executable, "tests/suggestions_test.py")
    run(sys.executable, "tools/eyes/write_packs_test.py")
    run(sys.executable, "tools/compare_objects_test.py")
    run(sys.executable, "tools/fast_memory_test.py")


def site():
    """The page that installs a ready firmware: every pack has what it needs for it, and no watch would be erased."""
    run(sys.executable, "tools/make_site_test.py")


def drawing_python():
    """A Python with what the drawing tools need."""
    folder = OUT / "drawings"
    run(sys.executable, "-m", "venv", folder)
    python = folder / ("Scripts/python.exe" if os.name == "nt" else "bin/python")
    run(python, "-m", "pip", "install", "--quiet", "--disable-pip-version-check", "-r", "tools/eyes/requirements.txt")
    return python


def drawings():
    """The table of the eyes is what the drawings give, and the drawing tools work."""
    python = drawing_python()
    run(python, "tools/eyes/bake_eyes.py", "--check")
    run(python, "tools/eyes/drawing_test.py")


def emscripten_is_there():
    return shutil.which("emcc") is not None


def page():
    """The page with the living eye: it shows the pictures that the tests look at, and writes the eyes that it shows."""
    if not emscripten_is_there():
        sys.exit("The page needs Emscripten (emcc): see tools/eyes_web/README.md.")
    run("emcmake", "cmake", "-S", "tools/eyes_web", "-B", OUT / "web", "-G", "Ninja")
    run("cmake", "--build", OUT / "web")
    run("node", "tools/eyes_web/test/styles.mjs", "write", OUT / "web/page", OUT / "written")
    run("cmake", "-S", "tools/eyes_web", "-B", OUT / "web_here", "-G", "Ninja", f"-DEYES_WEB_WRITTEN={OUT / 'written'}")
    run("cmake", "--build", OUT / "web_here")
    page, here, python = OUT / "web/page", OUT / "web_here", drawing_python()
    side_by_side(*(("node", f"tools/eyes_web/test/{name}.mjs", *what) for name, *what in (
        ("pack_files", page),
        ("styles", "compare", page, here),
        ("languages", page),
        ("characters", page),
        ("behaviour", page),
        ("same_pictures", page, here),
        ("stands_upright", page),
        ("shaking", page),
        ("written_files", page, python),
        ("editor", page),
        ("old_files", page),
        ("whole_style", page),
        ("help", page),
    )))


def idf_is_active():
    return "IDF_PATH" in os.environ and shutil.which("python") is not None


def drawing_calls(objects):
    """Where the drawing around the eye calls a function of the C library that copies or fills memory: the names of those
    functions, each behind its file. A copy of two pixels must be the compiler's own (__builtin_memcpy): std::memcpy is a
    call on the watch, for however few bytes, and none on this computer, so no test here would show it."""
    found = set()
    for name in ("halo", "inversion", "lid_line", "lids", "paint", "skin", "tears"):
        files = [*objects.rglob(f"app_eyes/engine/view/{name}.cpp.obj")]
        if len(files) != 1:
            sys.exit(f"{objects} has {len(files)} objects engine/view/{name}.cpp.obj, and not one.")
        for (section, _), (_, _, refers, _) in sections(files[0]).items():
            # What draws lies in the fast memory, or is a part of draw() that the compiler has taken out of it. The paint
            # has none of that memory, and draws with other functions too.
            if section.startswith(".iram1") or "4draw" in section or "5Paint" in section:
                found |= {f"{name}.cpp: {called}" for _, _, called, _ in refers if called in ("memcpy", "memmove", "memset")}
    return sorted(found)


def build_firmware(name, profile="OFF", soak=0, pack="", style="", opens="OFF"):
    """Builds one variant and stops at a warning. All share a folder: only main/ differs, and is compiled again."""
    if not idf_is_active():
        sys.exit("The firmware needs a shell where ESP-IDF v5.5.5 is active.")
    environment = dict(os.environ)
    environment.pop("IDF_COMPONENT_LOCAL_STORAGE_URL", None)  # See "It does not build?" in docs/FLASH.md.
    command = ["python", os.path.join(environment["IDF_PATH"], "tools/idf.py"), "-B", str(FIRMWARE),
               f"-DSDKCONFIG={FIRMWARE / 'sdkconfig'}", "-DIDF_TARGET=esp32s3", f"-DSTOPWATCH_EYES_PROFILE={profile}",
               f"-DSTOPWATCH_EYES_SOAK={soak}", f"-DSTOPWATCH_EYES_OPENS={opens}", f"-DEYES_PACK={pack}",
               f"-DEYES_STYLE={style}", "build"]
    print("+", *command, flush=True)
    warnings = []
    with subprocess.Popen(command, cwd=ROOT, env=environment, text=True, encoding="utf-8", errors="replace",
                          stdout=subprocess.PIPE, stderr=subprocess.STDOUT) as build:
        for line in build.stdout:
            print(line, end="", flush=True)
            if re.search(r"\bwarning:", line):
                warnings.append(line)
    if build.returncode:
        sys.exit(f"The firmware ({name}) does not build.")
    if warnings:
        sys.exit(f"The firmware ({name}) builds with {len(warnings)} warnings:\n" + "".join(warnings))
    if calls := drawing_calls(FIRMWARE / "esp-idf/main"):
        sys.exit(f"The firmware ({name}) calls a function for each few pixels that it draws:\n" + "\n".join(calls))
    print(f"The firmware ({name}) builds without a warning.", flush=True)


def firmware():
    """The firmware as it is, the one that opens the eyes by itself, the one that measures, one with a style in place of
    that of its pack, and that of every pack, without a warning. And with the largest pack that the engine takes: a value
    on the stack that grows with a pack is an error there (main/CMakeLists.txt)."""
    run(sys.executable, "fetch_repos.py")
    shutil.rmtree(FIRMWARE, ignore_errors=True)  # A file that is not compiled again does not show its warnings.
    build_firmware("default")
    build_firmware("STOPWATCH_EYES_OPENS", opens="ON")
    build_firmware("STOPWATCH_EYES_PROFILE", profile="ON")
    build_firmware("EYES_STYLE=cold", style="cold")
    for pack in sorted(file.parent.name for file in PACKS.glob("*/pack.h")):
        if pack != WATCH:  # That one is the firmware as it is.
            build_firmware(f"EYES_PACK={pack}", pack=pack)
    build_firmware("the largest pack", pack=LARGEST)
    build_firmware("the largest pack, STOPWATCH_EYES_PROFILE", profile="ON", pack=LARGEST)


def soak():
    """The six long tests that run on the watch: here they are only compiled."""
    run(sys.executable, "fetch_repos.py")
    for number in SOAKS:
        build_firmware(f"STOPWATCH_EYES_SOAK={number}", soak=number)


# The part `sum` belongs to a run in shares: it is not among those that run when none is named.
PARTS = {part.__name__: part for part in (folders, tests, sheets, previews, readme, site, drawings, page, firmware, soak)}
PARTS["sum"] = sum_of_shares
NEEDS = {"page": (emscripten_is_there, "Emscripten"),
         "firmware": (idf_is_active, "a shell where ESP-IDF v5.5.5 is active"),
         "soak": (idf_is_active, "a shell where ESP-IDF v5.5.5 is active")}


def main():
    names = sys.argv[1:]
    for share in [name for name in names if re.fullmatch(r"\d+/\d+", name)]:
        names.remove(share)
        SHARE[:] = map(int, share.split("/"))
        if not 1 <= SHARE[0] <= SHARE[1] or "tests" not in names:
            sys.exit(f"{share} is no share of the tests. The second of four is: tests 2/4")
    if unknown := [name for name in names if name not in PARTS]:
        sys.exit(f"{__doc__}\nThere is no part {', '.join(unknown)}. The parts are:\n"
                 + "\n".join(f"    {name:10}{part.__doc__}" for name, part in PARTS.items()))
    left_out = [] if names else [name for name, (is_there, _) in NEEDS.items() if not is_there()]
    for name in names or [name for name in PARTS if name not in (*left_out, "sum")]:
        print(f"\n== {name}: {PARTS[name].__doc__}", flush=True)
        try:
            PARTS[name]()
        except subprocess.CalledProcessError as error:
            sys.exit(f"{name} failed: {error}")
    print("\nAll of it passed.")
    for name in left_out:
        print(f"Not checked: {name}. It needs {NEEDS[name][1]}.")


if __name__ == "__main__":
    main()
