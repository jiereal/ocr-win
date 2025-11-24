var path = require('path')
var rootPath = path.resolve(__dirname, '../..')
var nodePath = path.join(rootPath, 'build/Release/ocrlitencnn_sdk.node')
var imgPath = path.join(rootPath, 'test/node/中文.png')
var modelsPath = path.join(rootPath, 'models')

console.log('rootPath: ' + rootPath)
console.log('nodePath: ' + nodePath)
console.log('imgPath: ' + imgPath)
console.log('modelsPath: ' + modelsPath)

console.log('require .node...')
var ocrlitencnn_sdk = require(nodePath)

console.log('initModules...')
ocrlitencnn_sdk.getImgDetectInstance().initModules(modelsPath)

console.log('detectImg...')
var t1 = ocrlitencnn_sdk.getImgDetectInstance().detectImg(imgPath)
console.log('detectImg result', t1)


process.exit(0)