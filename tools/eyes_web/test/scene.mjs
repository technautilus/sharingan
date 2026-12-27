// The scene of the tests: a list of calls of ../eye_api.h, as [name, number, ...]. The eye opens, comes to life, uses its
// power, is turned, changes and fights, in half a minute of its life. scene.cpp plays it on this computer.
const Refresh = 0.016822;  // Seconds: one picture of the panel.

// `eyes` is how many the pack has. With `begin` the watch is switched on by that instead: calls, and then a key takes the
// eye to where `key` says.
export function scene(eyes, begin = [["eye_open", 0, 2463534242]], key = (step) => ["eye_step", step]) {
  const calls = [...begin];
  let now = 0;
  const run = (seconds, finger = () => [0, 0, 0]) => {
    for (let time = 0; time < seconds; time += Refresh) {
      calls.push(["eye_touch", ...finger(time), now += 17], ["eye_draw", Refresh]);
    }
  };
  const tap = () => (run(Refresh, () => [1, 233, 233]), run(Refresh));
  run(7);
  for (let i = 0; i < 3; ++i) tap(), run(2.5);
  run(0.3, (time) => [1, Math.round(110 + 700 * time), 200]);
  run(2);
  for (const eye of [1, 1, -1, eyes >> 1]) calls.push(key(eye)), run(1.1);
  calls.push(["eye_shake", 2]), run(1.5), calls.push(["eye_shake", 0]), run(4);
  return calls;
}

// As scene.cpp reads them.
export const lines = (calls) => calls.map(([name, ...values]) => [name, values.length, ...values].join(" ")).join("\n") + "\n";
