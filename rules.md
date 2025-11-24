# AI 编程规则（最新修订）

## 技术栈  
   - 必须使用 **`node-addon-api@8`** 实现 Node 原生模块，禁止再使用 v8 / `NODE_MODULE` 旧 API。  

## 路径处理  
   - 所有文件/模型路径参数必须：  
     - 支持 **中文路径**（UTF-8）。  
     - 捕获并友好提示 **异常路径**（空字符串、非 UTF-8、文件不存在）。  

## 日志与异常  
   - 每个 **公开方法**（`InitModules`、`DetectImg`、`DetectImgAsync`）在 **入口** 打印 `[Method] 参数信息`。  
   - 使用 `try/catch` 或返回值捕获异常，**绝不抛未处理异常**。  

## Node.js插件类型定义规则
### 验证检查点
- **方法存在性**: 必须实现`getImgDetectInstance()`方法
- **参数验证**: 
  - `initModules`必须接受1个string参数
  - `detectImg`必须接受1个string参数并返回对象
  - `detectImgAsync`必须接受1个string参数和1个回调函数
- **返回值验证**: 所有方法返回值类型必须与定义匹配