// Run from Source with npm run build. Both HTML files work offline.
const fs = require("node:fs");
const z = require("node:zlib");
const { buildSync } = require("esbuild");
const read = path => fs.readFileSync(path,"utf8");
for (const type of ["driver","panel"]) {
    const panel = type === "panel";
    const modules = panel ? ["model","views","ui"] : ["model","ui"];
    const {outputFiles} = buildSync({
        stdin: {
            contents: modules.map(n=>read(type+"/"+n+".inc")).join("\n"),
            resolveDir: require("node:path").resolve(type)
        },
        bundle:true, write:false, format:"iife", minify:true, legalComments:"inline"
    });
    let html=read(type+"/index.html");
    if (panel) {
        const data=JSON.parse(z.gunzipSync(fs.readFileSync("panel/parts.json.gz")));
        data.wire=JSON.parse(read("panel/electro.json"));
        const payload=z.gzipSync(JSON.stringify(data),{level:5}).toString("base64");
        html=html.replace("PACKED",()=>payload);
    }
    const notice=read("node_modules/three/LICENSE")+"\n"+read("fflate-license.txt");
    html=html.replace("PROGRAM",()=>outputFiles[0].text.replaceAll("</script","<\\/script"))
             .replace("</style>",()=>"</style><!-- "+notice+" -->");
    fs.writeFileSync("../Workshop/"+(panel?"Panel":"Driver")+" viewer.html",html);
}
