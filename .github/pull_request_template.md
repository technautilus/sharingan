Closes #

<!-- The number of the issue, in the first line. Write "Part of #" if something of it stays open. No issue yet? Search, and
     open one that says what is wrong or wanted and when it is done. A repaired typing error needs none: delete the line. -->

<!-- One subject for each pull request. Keep the part that is yours, and delete the other one and the lines that do not fit.
     If both are yours, please split it: the engine first, then the pack. CONTRIBUTING.md says more about the two kinds. -->

**What it is:**

**A picture or a GIF of it:** <!-- for anything that is seen: the guide of the app has the commands -->

### A pack, or a part for one

For an eye or a character:

- **Who it is, and what it does that no other eye does:**
- **Sources** (episode, chapter, page; not the stills themselves):
- **Not known, or not possible yet:**
- [ ] The page of the pack has the profile of each eye, and each answer in it has a source or says *not known*.
- [ ] Each effect stands for something in its story. No value was taken over from another eye without a reason.
- [ ] With the pattern covered one could tell who it is.

For every pack or part:

- [ ] It touches nothing in `engine/` and nothing in `packs/uchiha/`.
- [ ] The tests with its name pass: `ctest --test-dir build/eyes_preview -R _<name>`
- [ ] Its page says what is seen, what is missing, and whether a watch has measured it.
- What its cost sheet says:

### The engine

- [ ] The sums in `tests/pictures/` are as they were, or I say below which eyes show something else, and why.
- [ ] The objects of the default firmware: the same, different (which ones), or not compared.
- [ ] If the drawing has something new: what it costs every watch, in cycles and in bytes of the fast memory.
- [ ] The tests find deliberate faults in it: I have added some to `tests/eye_faults.py`.
- [ ] A measuring run on a watch: done, or open for a maintainer.

### Both

- [ ] `python3 tools/check.py tests drawings` passes, or I say below what does not.
- [ ] I tried it on a watch: C152, C152-V11, or not at all.
- [ ] What comes from somebody else (a drawing, a picture, a font, a sound) is named with its licence.
