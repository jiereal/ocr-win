// main.js

// Modules to control application life and create native browser window
const { app, BrowserWindow, ipcMain } = require("electron");
const path = require("node:path");

// OCR 功能模块
const ocrSdk = require(path.join(__dirname, "../../build/Release/ocrlitencnn_sdk.node"));

let ocrInitialized = false;
let ocrInstance = null;

// 获取 OCR 实例（延迟初始化）
function getOCRInstance() {
  if (!ocrInstance) {
    ocrInstance = ocrSdk.getImgDetectInstance();
  }
  return ocrInstance;
}

// 初始化 OCR（只执行一次）
function initOCR() {
  if (ocrInitialized) {
    console.log("OCR already initialized");
    return true;
  }

  try {
    const rootPath = path.resolve(__dirname, "../../");
    const modelsPath = path.join(rootPath, "models");
    
    console.log("init OCR SDK...");
    console.log("modelsPath: " + modelsPath);
    
    const instance = getOCRInstance();
    if (!instance) {
      console.error("Failed to get OCR instance");
      return false;
    }
    
    const initRet = instance.initModules(modelsPath);
    if (!initRet) {
      console.error("Failed to init OCR models");
      return false;
    }
    
    ocrInitialized = true;
    console.log("OCR initialized successfully");
    return true;
  } catch (error) {
    console.error("OCR init failed:", error);
    return false;
  }
}

// OCR 检测函数（延迟初始化，避免析构问题）
async function performOCR() {
  console.log("arch: ", process.arch);
  
  try {
    // 确保 OCR 已初始化
    if (!initOCR()) {
      throw new Error("OCR initialization failed");
    }

    const rootPath = path.resolve(__dirname, "../../");
    const imgPath = path.join(rootPath, "test/electron/demo.png");
    
    console.log("imgPath: " + imgPath);

    return new Promise((resolve, reject) => {
      console.log("detectImgAsync...");
      const instance = getOCRInstance();
      if (!instance) {
        reject(new Error("Invalid OCR instance"));
        return;
      }

      instance.detectImgAsync(imgPath, function(text) {
        console.log("detectImgAsync callback output begin");
          console.log(text);
          console.log("detectImgAsync callback output end");
          resolve(text);
      });
    });
  } catch (error) {
    console.error("performOCR error:", error);
    throw error;
  }
}

const createWindow = () => {
  // Create the browser window.
  const mainWindow = new BrowserWindow({
    width: 800,
    height: 600,
    webPreferences: {
      preload: path.join(__dirname, "preload.js"),
      nodeIntegration: true,
      contextIsolation: false,
      // 增加内存限制
      additionalArguments: ['--max-old-space-size=4096']
    },
  });

  // 打印窗口创建成功日志
  console.log("[MAIN] BrowserWindow created.");

  // 监听窗口关闭
  mainWindow.on("closed", () => {
    console.log("[MAIN] BrowserWindow gone (closed).");
  });

  // 监听崩溃事件
  mainWindow.webContents.on("render-process-gone ", (event, killed) => {
    console.error("[MAIN] Renderer process CRASHED. Killed:", killed);
  });

  // 监听无响应
  mainWindow.on("unresponsive", () => {
    console.error("[MAIN] Window became unresponsive.");
  });

  // and load the index.html of the app.
  mainWindow.loadFile("index.html");

  // Open the DevTools.
  mainWindow.webContents.openDevTools();
};

// This method will be called when Electron has finished
// initialization and is ready to create browser windows.
// Some APIs can only be used after this event occurs.
app.whenReady().then(() => {
  console.log("[MAIN] App ready, creating window...");
  createWindow();

  // 注册OCR IPC处理程序
  ipcMain.handle('perform-ocr', async () => {
    try {
      const result = await performOCR();
      return result;
    } catch (error) {
      console.error("[MAIN] OCR Error:", error);
      throw error;
    }
  });

  app.on("activate", () => {
    // On macOS it's common to re-create a window in the app when the
    // dock icon is clicked and there are no other windows open.
    if (BrowserWindow.getAllWindows().length === 0) createWindow();
  });
});

// Quit when all windows are closed, except on macOS. There, it's common
// for applications and their menu bar to stay active until the user quits
// explicitly with Cmd + Q.
app.on("window-all-closed", () => {
  console.log("[MAIN] All windows closed. Quitting app (unless macOS).");
  if (process.platform !== "darwin") app.quit();
});

// 监听应用级崩溃
app.on("render-process-gone ", (event, webContents, killed) => {
  console.error("[MAIN] Renderer process CRASHED (app level). Killed:", killed);
});

// In this file you can include the rest of your app's specific main process
// code. You can also put them in separate files and require them here.