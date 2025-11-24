var path = require('path')
if (process.argv.length < 4) {
    return
}
var action = process.argv[2]
if (action == 'ocrlitecnn_dir') {
    var rootPath = path.resolve(__dirname, '.')
    var ocrlitecnn_dir = path.join(rootPath, 'libs')
    console.log(ocrlitecnn_dir)
}
else if (action == 'arch') {
    var arch = process.argv[3]
    if (arch === 'ia32') {
        console.log("x86")
    } else if (arch === 'x64') {
        console.log("x64")
    } else if (arch === 'arm64') {
        console.log("arm64")
    } else {
        console.log("unknown")
    }
}
else if (action == 'platform') {
    var arch = process.argv[3]
    var platform = process.platform
    if (platform == 'darwin') {
        if (arch === 'x64') {
            console.log("darwin-x64")
        } else if (arch === 'arm64') {
            console.log("darwin-arm64")
        } else {
            console.log("unknown")
        }
    } else if (platform == 'win32') {
        if (arch === 'ia32') {
            console.log("windows-x86")
        } else if (arch === 'x64') {
            console.log("windows-x64")
        } else {
            console.log("unknown")
        }
    } else {
        console.log("unknown")
    }
}