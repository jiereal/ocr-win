const ocrlitencnn = require("../../build/Release/ocrlitencnn_sdk.node");

// 使用 callback 的测试
function testAsyncWithCallback() {
  const detector = ocrlitencnn.getImgDetectInstance();

  // 初始化模型（需要提供正确的模型路径）
  const modelsPath = "./models";
  const initResult = detector.initModules(modelsPath);
  console.log("初始化结果:", initResult);

  // 使用 callback 的异步检测
  const imgPath = "./test/node/中文.png";
  console.log("开始 callback 异步检测...");

  detector.detectImgAsync(imgPath, (res) => {
    console.error("detectImgAsync return", res);
  });
}

testAsyncWithCallback();
