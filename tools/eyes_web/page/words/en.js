// The page in English. A language is one file like this: ../language.js says how the words come into the page, and
// ../../test/words.mjs that no language lacks one. {name} is a place that the page fills.
WORDS.en = {
  tag: "en",          // As a browser names the language.
  called: "English",  // In the switch on the page.

  title: "Irisling",
  languages: "Language",
  packList: "Packs",
  livingEye: "A living eye",
  eyeBefore: "The eye before",
  nextEye: "The next eye",
  tap: "Tap",
  tapDoes: "it uses its power",
  tapLooks: "it looks at you",
  drag: "Drag",
  dragDoes: "turn the pattern",
  dragLooks: "it looks at your finger",
  dragPushes: "push its iris",
  dragNothing: "it does not look at it",
  keysDo: "next eye",
  shake: "Shake",
  shakeDoes: "hold it to shake harder",
  sensorOn: "Use the motion sensor",
  sensorOff: "Turn the motion sensor off",
  sensorShake: "The motion sensor is on. Shake the phone.",
  sensorRefused: "The browser did not allow the motion sensor.",
  noSensor: "This device gives the page no motion readings.",
  signature: "Typical",
  never: "Never",
  shaken: "Shaken",
  makeOwn: "Copy and edit",
  edit: "Edit",
  eyeList: "Eyes",
  whatItIs: "Irisling is software for the M5Stack StopWatch, a watch with a round screen. It turns the screen into an eye. This page draws the eyes with the same code.",
  source: "Source",
  credits: "Credits",
  noName: "No name",
  myEye: "My {eye}",
  percent: "{n} %",
  pixels: "{n} px",

  // The editor.
  editor: "Editor",
  name: "Name",
  done: "Done",
  remove: "Remove",
  colours: "Colours",
  colour: "Colour",
  colourNumber: "Colour {n}",
  inTheMiddle: "in the middle",
  atTheRim: "at the rim",
  wayOut: "{part} of the way out",
  shapes: "Shapes",
  anotherShape: "Another shape",
  swapShape: "Another shape in its place",
  isPupil: "This shape is the pupil",
  holeIsPupil: "The hole in it is the pupil",
  pupilMoves: "A power that moves the pupil narrows and opens it. Other powers do not change it.",
  timesAround: "Times around",
  furtherOut: "Further out",
  angle: "Angle",
  noRoom: "There is no room for this shape: the watch shows {most} outlines at once.",
  pupil: "Pupil",
  size: "Size",
  rings: "Rings",
  anotherRing: "Another ring",
  distance: "Distance",
  width: "Width",
  darkness: "Darkness",
  stands: "How it stands",
  upright: "Upright",
  uprightFree: "free",
  uprightOne: "1 way",
  uprightWays: "{n} ways",
  mayTurn: "Its pattern may turn",
  standsStill: "The character of this eye never turns its pattern. It stands as it is drawn.",

  // Its character.
  likeWhom: "Behaves like {eye}.",
  likeNobody: "This eye has no character yet. The editor has a list to choose one from.",
  behaves: "Character",
  characterNone: "No character",
  characterText: "The eye behaves like this one, with its powers, in every pack.",
  characterNoneText: "This eye has no character. It looks about and blinks, and a tap makes it look at you. It has no power. Choose from the list whose character it gets.",
  characterInFile: "This eye has the character that the file gives it.",
  characterMissing: "This eye has no character. Its pack is a watch whose eye has no power. The section Character has a list to choose from.",
  noCharacter: "This eye has the character of an eye that this page does not have.",
  manyPowers: "The characters of these eyes have too many powers together for one file. Save fewer eyes in one file.",

  // How it behaves.
  stepBack: "Undo",
  stepOn: "Redo",
  acts: "How it behaves",
  onTap: "Tap",
  onWeak: "Light shaking",
  onAfter: "After it",
  onHard: "Hard shaking",
  onAfterHard: "After it",
  tapAsCharacter: "As its character",
  tapAsInFile: "As the file says",
  tapOnlyLook: "Only a look",
  tapOfCharacter: "Of its character",
  tapOthers: "Other powers",
  tapOneOf: "One of these: {powers}.",
  tapCannot: "This eye cannot show this power: its drawing lacks something that the power moves, as rings or a white. A tap only makes it look at you.",
  shakeDisturbed: "The look slips and the lids sink a little",
  shakeFight: "Wide open, the look jumps about",
  shakeUnmoved: "It looks at you, unmoved",
  shakeRocked: "The lids sink, it falls asleep",
  shakeShut: "It shuts until it is over",
  shakeAsLight: "As in light shaking",
  shakeDizzy: "Dizzy: the look swims",
  shakeKnockedOut: "Knocked out for a moment",
  shakeGesture: "It makes its gestures",
  afterBlink: "It blinks",
  afterGlare: "It glares and glows",
  afterSlowBlink: "It blinks slowly",
  afterGaze: "It looks at you for long",
  afterSleep: "It sleeps for some seconds",
  afterAsLight: "As after light shaking",
  afterGesture: "It makes a gesture",
  afterPower: "It uses its power",
  byItself: "By itself",
  actsBlinks: "Blinks",
  actsEvery: "every {n} s",
  actsNever: "never",
  actsBlinkTakes: "A blink takes",
  actsRests: "Rests on you",
  actsAsides: "Looks aside",
  actsJump: "A glance takes",
  actsDroop: "Upper lid hangs",
  actsDay: "In ten minutes it blinks {blinks} times and looks aside {asides} times.",
  actsOff: "All as its character does",
  noBehaves: "What the file says of how the eye behaves cannot be read.",
  noPower: "This eye shows a power that this page does not have.",
  habitValue: "The file has a wrong number for how the eye behaves: {name}.",

  // The eye around its pattern.
  around: "The eye around it",
  posedEye: "The eye with these lids",
  dragPoints: "Drag the points.",
  stopsHere: "This is as far as it goes. {text}",
  movedToo: "Moved with it: {names}.",
  oneOf: "“{name}”",
  between: ", ",
  repair: "Repair",
  makeFit: "Fit the iris to this pack",
  sentence: "{text}.",
  poseRest: "At rest",
  poseWide: "Wide open",
  poseGlare: "Glare",
  poseShut: "Shut",
  upperBend: "Upper bend",
  lowerBend: "Lower bend",
  bend: "Bend",
  groupIris: "Iris",
  groupWhite: "White",
  groupShadow: "Shadow",
  groupSkin: "Skin",
  groupPaint: "Shade and fold",
  groupLids: "A line along the lids",
  groupMore: "More",
  skinToRim: "Skin up to the rim",
  slowSkin: "A skin takes the watch much more time to draw. The count at the end of this column says what follows from it.",
  asInPack: "All as in the pack",

  // How it turns into the next eye, and back.
  comes: "How it comes and goes",
  quiet: "Quiet",
  quietText: "The pupil opens and closes. Nothing turns.",
  asInFile: "As in the file",
  fileNames: "The file names for this eye: {names}.",
  fileNamesNone: "The file names no change for this eye alone.",
  pace: "Duration",
  changeTurn: "Turn",
  changeBounce: "Swings over",
  changeFlare: "Lights up",
  changeDark: "Gets dark",
  seconds: "{n} s",
  changeTheirs: "With \"{eye}\" you see {change}: that eye names it, and is asked first.",
  changeNot: "With \"{eye}\" you see {change}: those two eyes cannot have the chosen one.",

  save: "Save",
  open: "Open",
  savedWrong: "The eye is saved. The pack that is open refuses it: {reason}",
  delete: "Delete",
  deleteSure: "Click again to delete",

  // Its cost sheet.
  onWatch: "On a watch",
  wholeSheet: "The whole sheet",
  counting: "Counting\u2026",
  counted: "{verdict} ({part} counted)",
  heavier: "This eye takes more work to draw than the default watch, which was measured. Where a scene is too much for 59 pictures a second, the watch goes on at an even 30 by itself. The movement is less smooth there, but even. This page always shows 59.",
  notHeavierYet: "No heavier than the measured watch up to now.",
  notHeavier: "No heavier than the watch as it comes, which was measured in time.",
  isNew: "new",
  noSheet: "The cost sheet is not there.",
  notCounted: "This eye could not be counted.",
  eyesCounted: "{verdict} ({done} of {all} eyes counted)",
  eyesNotCounted: "These eyes could not be counted: {eyes}.",
  between: ", ",

  // The files for a pull request.
  request: "For a pull request",
  close: "Close",
  fileName: "Name of the file",
  download: "Download",
  nameTaken: "There is an eye with this name already.",
  packTaken: "There is a pack with this name already.",
  styleTaken: "There is a style with this name already.",
  characterTaken: "There is a character with this name already.",
  nameWrong: "Small letters and digits, in words joined by one _, and no word of a programming language.",
  onePower: "An eye on a watch needs two powers, and this pack has only one for your eye. Choose another pack above the eye, or let its pattern turn.",
  putBoth: "Put these files into your copy of the repository and run {1}. {2} has the rest.",
  guide: "The guide",

  // What may be wrong with the file of an eye.
  notSaved: "This is not a saved eye.",
  otherVersion: "This eye was saved by another version of the page.",
  notInRange: "{what} must be a number from {least} to {most}.",
  noList: "The file has no sound list of {what}.",
  listColours: "colours",
  listShapes: "shapes",
  listRings: "rings",
  listCore: "distances of the core",
  noLevel: "The level of this eye is not known here.",
  colourForm: "A colour must be written as #rrggbb.",
  colourPlace: "The place of a colour",
  noDrawing: "This page has no drawing \"{drawing}\".",
  noPiece: "The drawing \"{drawing}\" has no such piece.",
  timesWhole: "A shape goes around a whole number of times.",
  shapeTimes: "How often a shape goes around",
  shapeOut: "How far out a shape is",
  shapeAngle: "The angle of a shape",
  onePupil: "One shape at most is the pupil. It goes around once and has one hole at most.",
  ringRadius: "The radius of a ring",
  ringWidth: "The width of a ring",
  ringStrength: "The strength of a ring",
  thePupil: "The pupil",
  theCore: "The core",
  uprightNumber: "In how many positions it stands upright",
  uprightWhole: "An eye stands upright in a whole number of positions.",
  turnsForm: "Whether its pattern may turn must be true or false.",
  colourOrder: "The colours must go from 0 to 1, each further out than the last.",
  coreOrder: "The core must go from the smaller distance to the larger one.",
  noKind: "The kind of this eye is not known here.",
  whiteForm: "Whether the eye has a white must be true or false.",
  listTags: "tags",
  noTag: "A tag of this eye is not known here.",
  noStyle: "The file has no sound style.",
  styleUnknown: "The style has a number that is not known here: \"{name}\".",
  styleValue: "The style has no sound \"{name}\".",
  noChange: "The change of this eye is not known here.",
  changeValue: "The number \"{name}\" of its change is not a number from 0 up.",
  outlineWhole: "The outline of the lids is not whole.",
  tooMany: "This eye has more shapes than the watch can show.",

  // With ?rate in the address.
  rate: "{rate} pictures a second\nlongest gap {gap} ms, {late} over {limit} ms\nready after {ready} ms at most\nin the last {seconds} seconds",

  // The file of a pack: one that a visitor opens, and one of their own eyes.
  openPack: "Open a pack file",
  packRefused: "This file cannot be opened. {reason}",
  packPlace: "Place in the file: {1}",
  packTooLarge: "It is larger than {most} MB. A pack file is smaller.",
  packUnread: "The browser could not read it.",
  packStyle: "A shape of the eye in it breaks a rule. {reason}",
  packWent: "The page has switched to the pack \"{pack}\", which fits this file best.",
  packFrom: "From this file: eyes, kinds and tags, shape of the eye, character, powers, changes.",
  // The same of an older file, which has no powers.
  packFromOld: "From this file: eyes, kinds and tags, shape of the eye, character, changes. From the pack \"{pack}\": powers.",
  packQuiet: "The file names no changes. Its eyes have a quiet one.",
  packNoTitle: "A pack without a title",
  packAuthor: "Author: {author}",
  packLicence: "Licence: {licence}",
  packEyes: "Eyes: {n}",
  packCredits: "Credits in the file",
  manyEyes: "There are more than 200 eyes.",
  manyOutlines: "The eyes have more than 1000 different outlines.",
  manyStyles: "The eyes have more than 17 different shapes, that of the pack included.",
  manyChanges: "The eyes have more than 16 different changes.",
  savePack: "Save a pack file",
  packTitle: "Title of the pack",
  yourName: "Author",
  yourLicence: "Licence",
  mayBeEmpty: "These three lines may stay empty.",
  allMyEyes: "All my eyes ({n})",
  packAsShown: "The file has the eyes as the pack \"{pack}\" shows them now. Each has its own character.",
  creditsWritten: "These credits are written into the file, because shapes of the eyes come from these drawings:",
  packNotSaved: "The file cannot be saved. {reason}",
  packEyeWrong: "The eye \"{eye}\" breaks a rule. {reason}",
  changeEye: "Change this eye",
  undoEye: "Undo the changes",
  undoSure: "Click again to undo",
  closeSure: "Close without saving?",
  packChanged: "Changed eyes: {eyes}. The file that you opened stays as it is. Save a new one to keep the changes.",
  packNewer: "This file has parts that this page does not know. A file that you save here does not have them.",
  packUnsaved: "The open file has changes that are not saved. Save it or close it first.",
  packOfFile: "The file has all its eyes ({n}), the changed ones as you see them now. Their characters are those of the file.",
  creditsKept: "These credits are written into the file: its own, and those of the drawings that you took shapes from.",
  eyesHeavier: "These eyes take more work to draw than the default watch, which was measured: {eyes}. Where a scene is too much for 59 pictures a second, the watch goes on at an even 30 by itself. This page always shows 59.",

  // The powers of all packs, by the names of their classes in effects/: the name in a list, and what is seen.
  powers: {
    Turn: ["Turn",
      "The pattern turns around once, fast at first and then slower."],
    Afterimage: ["Afterimage",
      "The pattern is seen twice for a moment and flows together again."],
    RingPush: ["Ring push",
      "The rings draw together slowly and are pushed out at once."],
    Glow: ["Glow",
      "The iris shines, and the light goes out slowly."],
    Negative: ["Negative",
      "Light and dark change places, and it flows back from the middle."],
    Blood: ["Blood",
      "Blood runs over the eye and runs off."],
    SoftBeats: ["Soft beats",
      "The look slips down shyly and comes back, and the iris swells twice, softly."],
    Farsight: ["Farsight",
      "The iris comes nearer in two short pulls, looks for a moment and goes back."],
    Tide: ["Tide",
      "Three slow swells with light, each larger than the one before."],
    Omen: ["Omen",
      "The eye lights up, looks at something beside you, and comes back to you."],
    ShySmile: ["Shy smile",
      "The look sinks, comes up again, and the lower lid smiles a little."],
    Verdict: ["Verdict",
      "Both lids narrow at once and stay so for two seconds."],
    Pang: ["Pang",
      "The lids press twice, the second time nearly shut, and rise slowly."],
    Discern: ["Discern",
      "The lids narrow, the iris draws together slowly, and both let go."],
    Heartbeat: ["Heartbeat",
      "The iris thumps in pairs, a strong beat and a weaker one, two or three times."],
    Cero: ["Gathered light",
      "Light gathers while the iris draws in. Then the iris and its light are thrown forward."],
    Eclipse: ["Eclipse",
      "The dark runs from the pupil over the iris until only a thin ring is left, and goes back."],
    Appraise: ["Appraise",
      "The eye looks at a point above you, one below, and back at you."],
    Sorrow: ["Sorrow",
      "The upper lid sinks slowly, hangs for a while, and comes back."],
    SandCoffin: ["Closing in",
      "The iris closes in slowly from all sides, is pressed small once, and opens again."],
    Clench: ["Clench",
      "The iris shrinks and trembles, harder and harder, and springs open."],
    MoonGaze: ["Moon gaze",
      "The eye looks up to one side for some seconds and is back at once."],
    HawkStrike: ["One cut",
      "The eye is before you with one thrust, stands still, and draws back."],
    Loom: ["Loom",
      "The eye grows slowly for three seconds and goes back."],
    Quarry: ["Quarry",
      "The lids narrow, and the look follows something from one side to the other."],
    FromAbove: ["From above",
      "The look and the upper lid sink slowly, rest there, and rise again."],
    Laugh: ["Laugh",
      "The lower lid comes up and the iris shakes in jerks. Then the eye is suddenly near."],
    Pounce: ["Pounce",
      "The iris draws back, shifts to and fro, and leaps at you."],
    Snicker: ["Snicker",
      "The look slides aside, the lower lid comes up, and the iris shakes a few times."],
    Smirk: ["Smirk",
      "The upper lid sinks a little, the lower one comes up, and the eye looks at you so for some seconds."],
    Beam: ["Beam",
      "The lower lid comes up at once in a smile, and the look is bright for as long."],
    Grin: ["Grin",
      "The lower lid grins for a second. Then the lids fly open and the iris comes nearer."],
    ChakraSurge: ["Surge",
      "The eye comes nearer in three waves, brighter with each, and lets go."],
    Outbreak: ["Outbreak",
      "The iris shrinks and trembles, breaks open with the lids torn wide, and sinks back."],
    Gather: ["Gather",
      "The pattern draws together for some seconds. Then the lids open wide and the iris comes nearer."],
    Sense: ["Sense",
      "The eye looks up and aside, back at you, opens wider and lights up once."],
    Cheer: ["Cheer",
      "The eye blinks, shuts in a laugh, and opens in a grin."],
    Sneer: ["Sneer",
      "The lower lid creeps up, stays for a second, and lets go."],
    DeepBreath: ["Deep breath",
      "The upper lid sinks half way, slowly, and rises again."],
    Notice: ["Notice",
      "The look jumps up and aside, stays for a second, and jumps back."],
    Twinkle: ["Twinkle",
      "The iris glows twice: a faint glint and then a brighter one."],
    Strike: ["Strike",
      "The eye draws back slowly, is large before you at once, and sinks back."],
    KillingIntent: ["Killing intent",
      "The lids close in slowly until a narrow gap looks at you, and let go."],
    SingleBlow: ["Single blow",
      "The eye looks aside in worry and back, narrows, and the iris thumps once."],
    Relish: ["Relish",
      "The lids narrow slowly in a small smile, stay so for some seconds, and let go."],
    Concern: ["Concern",
      "The look goes aside with worried lids, comes back, and the lower lid smiles a little."],
  },

  // The drawings of the shelf that no pack has: the page shows the name of the file. Other languages say theirs here.
  drawings: {},

  // The changes of main/apps/app_eyes/changes/, as [name on a button, what is seen].
  changes: {
    Tomoe: ["Tomoe",
      "The pattern turns slowly, and each new shape comes out of an old one."],
    Awakening: ["Awakening",
      "The shapes draw together, spin and are flung out into the new pattern."],
    Eternal: ["Joining",
      "The pattern stays, and the shapes that the other eye has more turn in from the rim and join it."],
    Ripples: ["Ripples",
      "Ripples run out from the pupil and push the old eye over the rim."],
    Waves: ["Waves",
      "Ripples run out from the pupil and push the old eye over the rim. Nothing turns."],
    Rings: ["Rings",
      "The pattern spins until it is only rings, and the new one comes out of them."],
    Kamui: ["Whirl",
      "The pattern whirls into the pupil, and the new one whirls out of it."],
    Snap: ["Snap",
      "The shapes fold over into the new ones, a little too far, and swing back."],
    Dilate: ["Wide pupil",
      "The pupil opens until only a thin ring of the iris is left, and closes on the new eye."],
    NewPupil: ["New pupil",
      "The middle flows into its new form, and the new colour runs out to the rim. Nothing turns."],
    Surface: ["Surfacing",
      "The pattern comes out of the iris where it stands. Nothing turns."],
    Bloom: ["Bloom",
      "The pattern sinks into the iris, and the new one grows out of the pupil. Nothing turns."],
    Kindle: ["Kindling",
      "The light of the iris goes out, and the new eye lights up in the dark. Nothing turns."],
  },

  // What the cost sheet counts, by the names in tests/eye_cost.h. These are English already.
  counts: {},
  // The numbers of a style, as [name on its control, what it is], by the names in engine/kinds/style.h: these are English
  // already, but for those that the page calls otherwise. And why the build refuses a style, by the sentences in
  // tests/eye_style_rules.h, which name things as the code does.
  fields: {
    inner: ["Left corner", "The corner of the eye at the left of the screen, from where the iris rests"],
    outer: ["Right corner", "The corner at the right"],
    wide_upper: ["Upper lid, wide open", "The upper lid wide open"],
    wide_lower: ["Lower lid, wide open", "The lower lid wide open"],
    rest_upper: ["Upper lid, at rest", "The upper lid as it rests"],
    rest_lower: ["Lower lid, at rest", "The lower lid as it rests"],
    glare_upper: ["Upper lid, glare", "The upper lid in the glare"],
    glare_lower: ["Lower lid, glare", "The lower lid in the glare"],
    shut: ["Shut", "Both lids, shut"],
    fold: ["Fold", "How wide the fold above the upper lid is, a line on the skin in the colour of “Lid line”: 0 is no fold"],
  },
  refusals: {
    "a number of the style is outside its range: {name} (field {number}) is {value}, and may be {least} to {most}.":
      "“{name}” is {value}. It can be {least} to {most}.",
    "the inner corner of Shape lies at the left of the middle, and the outer one at the right.":
      "The left corner has to be at the left of the middle, and the right corner at its right.",
    "both corners of Shape lie on the round screen: now they are at {a} and {b} of the way from the middle to its rim.":
      "Both corners have to lie on the round screen. If its rim is at 1, they are at {a} and {b}.",
    "White is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.":
      "The white needs a colour that the screen has: red and blue in steps of 8, green in steps of 4.",
    "LidLine is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.":
      "The line along the lids needs a colour that the screen has: red and blue in steps of 8, green in steps of 4.",
    "Skin is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.":
      "The skin needs a colour that the screen has: red and blue in steps of 8, green in steps of 4.",
    "LidShade is a colour that the panel has: red and blue are multiples of 8, and green is one of 4.":
      "The shade needs a colour that the screen has: red and blue in steps of 8, green in steps of 4.",
    "LidShade has no more of red, green or blue than the Skin has.":
      "The shade is painted on the skin: it cannot have more red, green or blue than the skin.",
    "the fold has the colour LidLine, which has no more of red, green or blue than the Skin has.":
      "The fold has the colour of the line along the lids, and is painted on the skin: that colour cannot have more red, green or blue than the skin.",
    "the skin ends beyond its full tone: SkinEnd is no less than SkinFull.":
      "“Skin end” cannot be less than “Skin full”.",
    "the iris stays on the screen when the eye looks as far as LookWide: now its rim comes to {a} of the way from the middle to the edge. Make IrisSize or LookWide smaller.":
      "The iris has to stay on the screen when the eye looks as far aside as it can. If the edge is at 1, its rim comes to {a}. Make “Iris size” or “Look wide” smaller.",
    "the tall iris stays on the round screen wherever the eye looks: at a look of {a} aside and {b} down its rim comes to {c} of the way from the middle to the edge. Make IrisTall, IrisSize, FightUp or FightDown smaller.":
      "The tall iris has to stay on the round screen wherever the eye looks. If the edge is at 1, its rim comes to {c}. Make “Iris tall”, “Iris size”, “Fight up” or “Fight down” smaller.",
    "wide open, the upper lid stands clear of the iris: raise the first arc of Shape, at {a} radii beside the middle.":
      "Wide open, the upper lid cannot touch the iris. Under “Wide open”, its point has to be higher.",
    "wide open, the shadow stands clear of the iris: a smaller ShadowDeep, or a higher upper lid, at {a} radii beside the middle.":
      "Wide open, the shadow cannot touch the iris. Make “Shadow deep” smaller, or move the upper lid up under “Wide open”.",
    "wide open, the lower lid stands clear of the iris: lower the second arc of Shape, at {a} radii beside the middle.":
      "Wide open, the lower lid cannot touch the iris. Under “Wide open”, its point has to be lower.",
    "the middle of the pupil is seen between the lids at rest: now the upper lid is {a} radii below it, and the lower one {b}.":
      "At rest, the middle of the pupil has to be seen between the lids.",
    "the middle of the pupil is seen between the lids alert: now the upper lid is {a} radii below it, and the lower one {b}.":
      "In a fight, the middle of the pupil has to be seen between the lids. “Upper alert” and “Lower alert” say how far they close.",
    "the middle of the pupil is seen between the lids bored: now the upper lid is {a} radii below it, and the lower one {b}.":
      "When the eye is bored, the middle of the pupil has to be seen between the lids. “Upper bored” and “Lower bored” say how far they close.",
    "the middle of the pupil is seen between the lids in the glare: now the upper lid is {a} radii below it, and the lower one {b}.":
      "In the glare, the middle of the pupil has to be seen between the lids.",
    "a lid that closes goes one way only: at {a} of its way the eye opens again. The arc for shut and the arcs for rest need about the same pull.":
      "A lid that closes goes one way only, and here the eye would open again on the way. The lids need about the same bend under “Shut” and “At rest”.",
    "shut, no light is left between the lids.":
      "Shut, no light can be left between the lids.",
    "IrisSize is {a}. The style of a pack may have {b} to {c}.":
      "“Iris size” is {a}. A pack can have {b} to {c}.",
    "IrisSize is {a}, and the style of the pack has {b}. A single eye can be smaller than its pack, not larger.":
      "This pack has no room for an iris of {a}: it has {b} at most. The iris is shown smaller here. The files of the eye keep its size.",
    "IrisSize is {a}. A single eye can be as small as {b} in this pack, not smaller.":
      "This pack has no iris as small as {a}: {b} is the least. The iris is shown larger here. The files of the eye keep its size.",
    "without WholeEye an eye cannot have an IrisSize of its own.":
      "With “Whole eye” off, the iris has the size of the pack.",
    "HaloReach is {a}. In this pack it can be {b} at most.":
      "“Halo reach” is {a}. In this pack it can be {b} at most.",
    "two streaks of blood stand too near to each other: they need {a} radii between them. Fewer BloodStreaks, thinner ones, or BloodLeft and BloodRight further apart.":
      "Two streaks of blood are too near to each other. Make “Blood streaks” or their width smaller, or move the left and the right one apart.",
    "with Round the line has no tips: make TipIn, TipOut and TipOutDrop 0.":
      "With “Round” the eye has no corners, so the line along the lids has no tips: “Tip in”, “Tip out” and “Tip out drop” have to be 0.",
  },
  // Why a pack file is refused, by the sentences of engine/pack/ and engine/play/track.h in main/apps/app_eyes/: those
  // are for whoever reads its code.
  reasons: {
    "the file does not lie at a multiple of 4":
      "The page has put the file in a wrong place of its memory.",
    "this is no pack":
      "It is not a pack file.",
    "this engine does not read this version":
      "It was written for another version of the format.",
    "it needs more words than this engine has":
      "It needs a newer version of this page.",
    "a length is not what is there":
      "It is damaged or cut short: a length in it does not match its content.",
    "the checksum is another one":
      "It is damaged: its checksum does not match its content.",
    "the numbers must go up":
      "Its parts are in the wrong order, or one is there twice.",
    "it must be there":
      "A part that every pack needs is missing.",
    "this engine does not know it, and it is marked as needed":
      "It needs a part that this page does not know.",
    "it has another type than it should have":
      "A value has another type than the format says.",
    "it is out of its range":
      "A number or a length is outside its range.",
    "there are more than the record sizes says":
      "It has more of something than it states at its beginning.",
    "it is no finite number":
      "A value is not a number.",
    "it is no UTF-8 text":
      "A text is not valid UTF-8.",
    "there is no such outline":
      "A shape uses an outline that is not in the file.",
    "it has a word that the pack does not list, or has one twice":
      "An eye has a kind or a tag that the pack does not list, or has a tag twice.",
    "the pack does not have so many of them":
      "An eye uses a shape of the eye or a character that is not in the file.",
    "it breaks a rule":
      "A value breaks a rule of the format.",
    "there must be zeros up to the next multiple of 4":
      "A gap between two parts is not filled with zeros.",
    "there is no room for it":
      "There is not enough memory for it.",
    "the record sizes says another number of them":
      "It states another number of shapes of the eye or of characters than it has.",
    "words have small letters, digits and _, one space between them, none is there twice, and there are 255 kinds and 15 tags at most":
      "Kinds and tags have small letters, digits and _, each is listed once, and a pack has 255 kinds and 15 tags at most.",
    "the eye that is shown first is one of the eyes":
      "The eye that is to be shown first is not in the file.",
    "the id of an eye has small letters, digits and _, and its core goes from the smaller to the larger":
      "The file name of an eye has small letters, digits and _, and its core goes from the smaller distance to the larger one.",
    "the stops go from the middle, 0, to the rim, 1, each further out than the last":
      "The colours of an eye must go from 0 to 1, each further out than the last.",
    "HoldFrom and HoldTo are 0.1 or more: an eye that rests for no time never gets on":
      "An eye must rest for at least 0.1 seconds between two movements.",
    "AwayMost is more than AwayOf: it is what that grows to. 0 if it does not grow":
      "The eye gets bored more often the longer nobody touches it. The largest number for that must be greater than the first one, or 0.",
    "GlanceOf, AwayOf or AwayMost, StareOf, EmberOf and GestureOf are 90 together at most: the other times it rests on you and blinks":
      "Glances, boredom, stares, glowing and gestures together must be at most 90 of 100 times.",
    "QuickOf, SlowOf and HalfOf are 100 together at most":
      "Quick, slow and half blinks together must be at most 100 of 100 times.",
    "BriefOf and LongOf are 100 together at most":
      "Short and long rests together must be at most 100 of 100 times.",
    "OpenOf and StillOf are 100 together at most":
      "When the eye uses its power, opening its lids and keeping them still together must be at most 100 of 100 times.",
    "the shortest blink is shut for a picture, or it may never be seen shut: LidHeld times QuickFrom, or SlowFrom":
      "The shortest blink is so short that the eye may never be seen shut.",
    "FightUntil is less than FightFrom, or a fight would begin and end in every picture":
      "The shaking that ends a fight must be weaker than the shaking that begins it.",
    "TapWaitFrom is TapWaitTo at most":
      "The shortest wait after a tap must not be longer than the longest one.",
    "an eye that lets you wait after a tap shows at once that it has felt it: FingerTight is 0.01 or more":
      "An eye that waits after a tap must draw its pattern together a little under the finger, by 0.01 or more.",
    "BlinkEvery is more than twice BlinkSpread and a blink, or two of them would run into each other":
      "For regular blinks the time between them is too short: two blinks would overlap.",
    "BlinkBefore and AsideBefore are 4 together at most":
      "Before it uses its power, a blink and a look aside together must be at most 4 of 4 times.",
    "AfterFrom is AfterTo at most":
      "After shaking, the shortest time must not be longer than the longest one.",
    "lids that slant below 0 are worried, and WorryMost says how far this eye worries: it is 0":
      "The lids slant as in a worried eye, but the eye has 0 for how worried it can look.",
    "lids that slant above 0 are angry, and AngerMost says how angry this eye gets: it is 0":
      "The lids slant as in an angry eye, but the eye has 0 for how angry it can look.",
    "RestSmile is a part of SmileMost, which says how far this eye smiles: it is 0":
      "The eye smiles at rest, but has 0 for how far it can smile.",
    "an event has an answer that it cannot have":
      "An event has an answer that this event cannot have.",
    "an eye that is knocked out needs a sign: KnockOut names none":
      "An eye that hard shaking knocks out needs a sign that it shows then.",
    "each event is there once, in the order of their numbers":
      "In the list of what an eye does, each event must stand once, and in the right order.",
    "only a power and gestures have a list of effects":
      "Only a power and gestures have a list of effects.",
    "a gesture is an effect by its name, and not \"every\", and closes nothing":
      "A gesture must be named by its effect. \"every\" is not allowed, and a gesture cannot end a power.",
    "the shapes of an eye have more edges than an iris of this size has room for":
      "The shapes of an eye are too many or too jagged for the size of its iris.",
    "an effect is over after 30 seconds at most, also for the slowest eye of the pack":
      "With the slowest eye of the pack an effect lasts longer than 30 seconds.",
    "a contour lies less than 270 from the middle of the eye":
      "A shape lies too far from the middle of the eye.",
    "the rings go outward, each by 1 or more":
      "The rings of an eye must go outward, each further out than the last.",
    "the third number of an arc says how hard it is pulled: 0.05 to 8":
      "The bend of a lid must be from 0.05 to 8.",
    "the iris of the first look is 0.27 to 0.76 of the screen":
      "The iris must take 27 % to 76 % of the screen.",
    "the first look has the largest iris, and sizes says how large":
      "The first shape of the eye must have the largest iris, and the file must state its size.",
    "only a look with the whole eye has an iris of another size than the first look":
      "Only a shape with the whole eye may have an iris of another size than the first one.",
    "an iris is at least 0.6 of that of the first look":
      "The iris must be at least 0.6 of the size of that of the first shape of the eye.",
    "the iris of the first look, times 1 + the reach of the halo, is 1.406 at most":
      "The halo reaches too far for an iris of this size.",
    "there are 0.3 radii of the iris between two streaks of blood":
      "Two streaks of blood are too close to each other.",
    "a shape has an ink that its eye has":
      "A shape has an ink that its eye does not have.",
    "a light has an ink that its eye has, and is not the pupil":
      "A light needs an ink that its eye has, and it cannot be the pupil.",
    "an eye has no more than 36 shapes with its lights":
      "An eye has room for 36 shapes, with its lights.",
    "a line around a round opening has no tips":
      "The line has tips, but a round opening has no corners for them.",
    "no iris is larger than that of the first look":
      "An iris must not be larger than that of the first shape of the eye.",
    "\"every\" and \"none\" stand alone on a list of effects":
      "On a list of effects, \"every\" and \"none\" must stand alone.",
    "\"none\" stands alone on a list of gestures, and \"every\" on no such list":
      "On a list of gestures, \"none\" must stand alone, and \"every\" is not allowed.",
    "\"none\" stands alone on a list of changes":
      "On a list of changes, \"none\" must stand alone.",
    "a pack with the record effects says in its head which words it needs":
      "It has effects, but does not say which version of their format it needs.",
    "no two effects have one name":
      "Two effects have the same name.",
    "an effect goes with one that the pack has":
      "An effect belongs with another one that is not in the file.",
    "an effect goes with one that goes with no other and does not close the power":
      "An effect belongs with one that belongs with another itself, or that only ends a use of the power.",
    "no effect is called \"every\" or \"none\"":
      "An effect must not be called \"every\" or \"none\".",
    "an effect is over after 30 seconds at most":
      "An effect lasts longer than 30 seconds.",
    "a track has a key":
      "A movement of an effect has no step.",
    "a track has an out":
      "A movement of an effect changes nothing in the eye.",
    "beats go from 1 or more up":
      "A movement must come at least once, and its smaller number of times must be first.",
    "all beats of a track have 8 keys together at most":
      "With all its repeats a movement has more than 8 steps.",
    "the time between two beats is 0 or more, and not in the pace of a key":
      "The time between two repeats of a movement is below 0, or in a unit that is not allowed there.",
    "there is time between two beats":
      "There must be time between two repeats of a movement.",
    "a key comes at 0 or later, and not in the pace of a key":
      "The time of a step is below 0, or in a unit that is not allowed there.",
    "what the dice give goes from the smaller to the larger":
      "Of a random number the smaller limit must be first.",
    "a key is like an earlier one of its track":
      "A step may repeat the target only of an earlier step of the same movement.",
    "a key has a pace above 0, and not in that of a key":
      "A step needs a speed above 0, in a unit that is allowed there.",
    "a key is held for 0 seconds or more":
      "A step is held for less than 0 seconds.",
    "a key that is held has a pace for its way back":
      "A step that is held needs a speed for its way back.",
    "a key takes the stare off only in a track with one out that adds the value as it is":
      "A step subtracts what the stare does, but its movement changes more than one thing, or does not add its value unchanged.",
    "a key takes off what the stare does to its own number":
      "A step subtracts what the stare does to something else than its movement changes.",
    "a key that takes the stare off goes to one side only":
      "A step that subtracts what the stare does must not change its direction at random.",
    "a track comes to rest: its last key is held or goes to 0, and each key if a cut lets it finish":
      "A movement never ends: its last step must go back to 0. If the movement is finished when something interrupts it, every step must.",
    "a turn goes by steps, and nothing else does":
      "A turn of the pattern must be added step by step, and nothing else may be.",
    "an out takes off what the stare does to its own number, and only if it adds":
      "A movement may subtract only what the stare does to the same thing, and only if it adds its value.",
    "what settles is seen by its steps":
      "A movement that settles must be added step by step.",
    "what settles is one key, at once, and not held":
      "A movement that settles has one step, which begins at once and is not held.",
    "what settles has its own end, and no cut":
      "A movement that settles ends by itself: it must not state another end.",
    "of what settles nothing is left after 8, in the pace of its key":
      "For a movement that settles, the time at its end must be 8, counted in the speed of its step.",
    "only the first key of a track can settle":
      "Only the first step of a movement can settle.",
    "a track has a size above 0 at which it counts as gone":
      "A movement must state a value above 0 below which it counts as over.",
    "a track that a cut sends to rest has a pace for it":
      "A movement that stops when something interrupts it needs a speed for that.",
    "what comes after the last key is in seconds or in the pace of that key":
      "The times after the last step are in a unit that is not allowed there.",
    "after its last key a track is held for 0 or more, and is over then or later":
      "The times after the last step must be 0 or more, and a movement must not be over before it is no longer held.",
    "a motion comes and leaves, each in a time that ends":
      "The negative or the blood needs a time above 0 to come and to leave.",
    "a flow leaves faster than it comes":
      "The blood must leave faster than it comes.",
    "a motion stays for a time that ends":
      "The time for which the negative or the blood stays must be above 0, with the smaller limit first.",
    "an effect has a name":
      "An effect has no name.",
    "what an effect goes with has a name":
      "An effect belongs with one that has no name.",
    "what closes the power goes with no other effect":
      "An effect that ends a use of the power must not belong with another one.",
    "an effect does not go with itself":
      "An effect belongs with itself.",
    "an effect is for eyes with a white, without, or both":
      "An effect does not state correctly whether it is for eyes with a white.",
    "the tags that an effect asks for are words, each there once":
      "The tags that an effect asks for are not written correctly, or one is there twice.",
    "an effect has tracks or a motion, and not both":
      "An effect has both movements and a negative or blood. Only one of them is allowed.",
    "an effect has a track or a motion":
      "An effect does nothing.",
    "the first track follows none":
      "The first movement of an effect cannot follow another one.",
    "what settles follows no track, and none follows it":
      "A movement that settles must not follow another one, and none may follow it.",
    "all tracks together take a number of the pose no further than the drawing is made for":
      "The movements of an effect go further than the eye can be drawn.",
    "its turn must be from 0 to two whole turns":
      "A change turns the eye by less than 0 or by more than two whole turns.",
    "its pace must be from 1 to 25":
      "The speed of a change must be from 1 to 25.",
    "its bounce must be a part of the way from 0 to less than a half":
      "A change may swing past its end by less than half of its way.",
    "its pull must be a part from 0 to less than 1":
      "In a change the shapes may draw together by 0 or more, and by less than 1.",
    "its flare must be a part from 0 to 1":
      "A change may light up the iris by 0 to 1.",
    "its shutter must be a part above 0 and up to 1: feel::Shutter is the usual one":
      "The blur of the movement in a change must be above 0 and at most 1. The usual value is 0.85.",
    "its smear must be from 0 to a whole turn":
      "The additional blur of a change must be from 0 to a whole turn.",
    "dissolve must be a part of the way from 0 to 1":
      "The time in which the blur and the dark of a change come and go must be from 0 to 1 of its way.",
    "its swing must be a whole turn or less, to either side":
      "On their way the shapes of a change may turn by a whole turn at most, to either side.",
    "its pupil and swell must be 0 or more, and together no larger than the iris":
      "In a change the pupil becomes larger than the iris, or its size is below 0.",
    "dark must be a part from 0 to 1":
      "A change may darken the iris by 0 to 1.",
    "a piece of the way, such as morph or spread, must go from a smaller to a larger number, both from 0 to 1":
      "A part of a change ends before it begins, or lies outside the change.",
    "something of it still changes after the end of the way: with a smear, rings.to + dissolve must be 1 or less, and in the dark darkened.to + dissolve":
      "The blur or the dark of a change is not gone when the change ends.",
    "its shapes can do only one of these: go with the ripples, come in as guests, stay in their place, or sink":
      "The shapes of a change must do only one of these: move with the ripples, come in from the rim, stay in their place, or sink.",
    "no change is called \"none\"":
      "A change must not be called \"none\".",
    "a change is at rest after 4 seconds at most":
      "A change lasts longer than 4 seconds.",
    "no two changes have one name":
      "Two changes have the same name.",
    "the change for every two eyes is one that the pack has":
      "The change for all eyes is not in the file.",
    "the change for every two eyes has no ripples and no guests: not every two can have it":
      "The change for all eyes has ripples, or shapes that come in from the rim. Not all eyes can have that.",
  },
};
