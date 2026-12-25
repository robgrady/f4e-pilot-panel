// From Source, npm run build produces five standalone HTML files.
const fs = require("node:fs");
const z = require("node:zlib");
const {buildSync} = require("esbuild");
const read = name => fs.readFileSync(name,"utf8");
const files = {
  panel: "Panel viewer", driver: "Driver viewer", downloads: "Downloads",
  button: "Reference/Button viewer", selector: "Reference/Selector viewer"
};
for (const [type, target] of Object.entries(files)) {
    const reference = ["button","selector"].includes(type);
    const modules = type==="panel" ? ["model","views","ui","review"] :
                    type==="driver" ? ["model","ui","review"] :
                    reference ? ["ui"] : [];
    const script = [
        'import {feedback,member,bounded,pose,restorePose} from "../feedback.js"',
        ...modules.map(n=>read(type+"/"+n+".inc")),
        reference ? read("reference.inc") : "",
        type==="downloads" ? "feedback('downloads','Downloads.html',()=>({label:'Downloads',details:'Workshop files'}))" : ""
    ].join("\n");
    const {outputFiles} = buildSync({
        stdin:{contents:script,resolveDir:require("node:path").resolve(type)},
        define:{SELECTORS:String(type==="selector")},
        bundle:true,write:false,format:"iife",minify:true,legalComments:"inline"
    });
    let html=read(type+"/index.html");
    if (type==="panel") {
        const data=JSON.parse(z.gunzipSync(fs.readFileSync("panel/parts.json.gz")));
        data.wire=JSON.parse(read("panel/electro.json"));
        const payload=z.gzipSync(JSON.stringify(data),{level:5}).toString("base64");
        html=html.replace("PACKED",()=>payload);
    } else if(reference) {
        const assets=z.gunzipSync(fs.readFileSync(type+"/assets.json.gz")).toString();
        html=html.replace("ASSET_DATA",()=>assets);
    }
    const notice=read("node_modules/three/LICENSE")+"\n"+read("fflate-license.txt");
    html=html.replace("PROGRAM",()=>outputFiles[0].text.replaceAll("</script","<\\/script"))
             .replace("</style>",()=>read("feedback.css")+"</style><!-- "+notice+" -->");
    fs.writeFileSync("../Workshop/"+target+".html",html);
}
