// The Python site builder uses this same bundle online and in the offline workshop.
const {buildSync} = require("esbuild");
const {outputFiles} = buildSync({
  entryPoints: [__dirname + "/app.js"],
  bundle: true, write: false, format: "iife", minify: true,
  legalComments: "inline", target: "es2020"
});
process.stdout.write(outputFiles[0].text.replaceAll("</script", "<\\/script"));
