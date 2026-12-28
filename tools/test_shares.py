"""Deals the tests of the computer out to several machines: `python3 tools/check.py tests 2/4` runs the second of four shares.

Every machine works the shares out for itself, from the same files and by the same rule, so all come to the same ones:

- Each choice of the eye has a library of its own, with the whole engine in it. What uses one library stays together, as
  the library is most of the work. So do the tests that need the programs of two libraries, and the sheets of all packs.
- The largest of these groups goes to a share first, and each one to the share that has the least to do until then.

A share also builds the programs of its libraries that are no tests, such as the previews: together the shares build all
that a build without a share does. What a share has run it writes to a file, and `python3 tools/check.py sum` compares
the files of all shares with the whole list.
"""

import json
from pathlib import Path
import re
import subprocess

COMPILE = 3  # The seconds that one core of GitHub needs for a file, about.
# And for the tests that need more than a second or two. A number that is wrong makes a share longer, and loses no test.
SECONDS = {"eye_cost_test": 260, "eye_change_test": 120, "eye_change_test_": 15, "eye_change_test_still": 130,
           "eye_change_test_still_all_changes": 60, "eye_change_test_all_changes": 45, "eye_change_test_three_sizes": 55,
           "eye_screen_test": 55, "eye_spin_test": 45, "eye_rest_test": 20, "eye_character_test": 12, "eye_pack_test": 8,
           "pictures_of_uchiha": 20, "pictures_compiled_uchiha": 20, "pictures_": 4, "eye_skin_test": 15, "eye_outlines_test": 30, "eye_iris_test": 15}


def ask(build):
    """Makes the next run of CMake in this folder write down its programs."""
    query = build / ".cmake/api/v1/query/codemodel-v2"
    query.parent.mkdir(parents=True, exist_ok=True)
    query.touch()


def seconds(test):
    """About how long a test runs: the longest name in the table that it begins with says it."""
    return SECONDS.get(max((name for name in SECONDS if test.startswith(name)), key=len, default=""), 1)


def all_tests(build):
    """The names of all tests, as ctest lists them."""
    listed = subprocess.run(["ctest", "--test-dir", str(build), "--show-only=json-v1"], check=True, stdout=subprocess.PIPE)
    return [test["name"] for test in json.loads(listed.stdout)["tests"]]


def programs(build):
    """Every program of this build, with the files that are compiled for it, by its path. And the file of each library."""
    reply = build / ".cmake/api/v1/reply"
    index = json.loads(max(reply.glob("index-*.json")).read_text(encoding="utf-8"))
    model = json.loads((reply / index["reply"]["codemodel-v2"]["jsonFile"]).read_text(encoding="utf-8"))
    targets = [json.loads((reply / target["jsonFile"]).read_text(encoding="utf-8"))
               for target in model["configurations"][0]["targets"]]
    targets = {target["id"]: target for target in targets}
    root = Path(model["paths"]["source"]).parent
    compiled = {name: sum("compileGroupIndex" in source for source in target.get("sources", []))
                for name, target in targets.items()}
    found = {}
    for name, target in targets.items():
        # A component that somebody has fetched may bring programs of its own.
        if target["type"] != "EXECUTABLE" or (root / "components") in (root / target["paths"]["source"]).parents:
            continue
        libraries = [each["id"] for each in target.get("dependencies", []) if compiled.get(each["id"], 0) > 1]
        found[target["artifacts"][0]["path"]] = (target["name"], compiled[name], libraries)
    return found, compiled


def programs_of_tests(build, found):
    """The programs that each test runs. As long as they are not built, ctest does not say it: its files do."""
    of_tests = {}
    for file in build.rglob("CTestTestfile.cmake"):
        for name, command in re.findall(r'^add_test\((?:\[=*\[|")(.+?)(?:\]=*\]|") (.*)\)$', file.read_text(encoding="utf-8"),
                                        re.M):
            paths = [path.split("=", 1)[-1] if path.startswith("-D") else path for path in re.findall(r'"([^"]*)"', command)]
            inside = [Path(path).relative_to(build).as_posix() for path in paths if Path(path).is_relative_to(build)]
            of_tests[name] = [path for path in inside if path in found]
    return of_tests


def shares(build, count, together):
    """The shares: for each one the names of its tests and those of its programs. The programs `together` are in the first
    one."""
    found, compiled = programs(build)
    tests = all_tests(build)
    of_tests = programs_of_tests(build, found)
    if missing := [test for test in tests if test not in of_tests]:
        raise SystemExit(f"No file of ctest has the tests {', '.join(missing)}.")

    # Groups that grow together. Each knows only one of its members, which knows another, up to the one that stands for all.
    leads = {}

    def lead(member):
        while leads.setdefault(member, member) != member:
            member = leads[member]
        return member

    def join(members):
        for member in members:  # The first one too: a member that is alone is a group.
            leads[lead(member)] = lead(members[0])

    for path, (_, _, libraries) in found.items():
        join([path, *libraries])
    for test in tests:
        join([("test", test), *of_tests[test]])
    names = {name: path for path, (name, _, _) in found.items()}
    join([names[name] for name in together])

    groups, work = {}, {}
    for member in list(leads):
        group = lead(member)
        in_tests, in_programs = groups.setdefault(group, ([], []))
        work.setdefault(group, 0)
        if member in found:
            in_programs.append(found[member][0])
            work[group] += COMPILE * found[member][1]
        elif member in compiled:
            work[group] += COMPILE * compiled[member]
        else:
            in_tests.append(member[1])
            work[group] += seconds(member[1])
    first = lead(names[together[0]])
    dealt = [([], [], [0]) for _ in range(count)]
    for group in sorted(groups, key=lambda group: (group != first, -work[group], sorted(map(sorted, groups[group])))):
        share = dealt[0] if group == first else min(dealt, key=lambda share: share[2][0])
        share[0].extend(groups[group][0])
        share[1].extend(groups[group][1])
        share[2][0] += work[group]
    print("The work of the shares, in seconds of one core, about:", *(share[2][0] for share in dealt), flush=True)
    return [(sorted(share[0]), sorted(share[1])) for share in dealt]
