const express = require("express");
const { execFile } = require("child_process");
const path = require("path");

const app = express();     
const engine = path.join(
  __dirname,
  process.platform === "win32" ? "engine.exe" : "engine",
);

// Run the C++ program and pass its JSON output to the browser
function run(args, res) {
  execFile(engine, args, { cwd: __dirname, timeout: 3000 }, (err, out) => {
    if (err)
      return res
        .status(500)
        .json({ error: "C++ engine failed. Did you compile it?" });
    res.type("json").send(out);
  });
}

app.use(express.static(path.join(__dirname, "public")));
app.get("/api/places", (req, res) => run(["places"], res));
app.get("/api/route", (req, res) => {
  const { from, to, mode } = req.query;
  run([mode === "stops" ? "stops" : "shortest", String(from), String(to)], res);
});
app.listen(3000, () => console.log("Open http://localhost:3000"));
