const { ipcRenderer } = require("electron");

window.addEventListener("DOMContentLoaded", () => {
  const replaceText = (selector, text) => {
    const element = document.getElementById(selector);
    if (element) element.innerText = text;
  };

  for (const dependency of ["chrome", "node", "electron"]) {
    replaceText(`${dependency}-version`, process.versions[dependency]);
  }

  // 通过 IPC 调用主进程的 OCR 功能
  ipcRenderer.invoke('perform-ocr').then((text) => {
    const element = document.getElementById("ocr");
    if (element) element.innerText = text;
  }).catch((error) => {
    console.error("OCR Error:", error);
    const element = document.getElementById("ocr");
    if (element) element.innerText = "OCR 识别失败: " + error.message;
  });
});
