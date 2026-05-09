// lesson2.js - 演示 C++ <-> JS 双向数据交互
// 本脚本定义函数和数据，由 C++ 端调用和读取

api.log("Lesson 2 脚本开始执行");

// =============================================
// 为演示 1 定义: 一个可被 C++ 调用的函数
// =============================================
function greet(name) {
    let message = "你好, " + name + "! 来自 JS 的问候";
    api.log(message);
    return message;
}

// =============================================
// 为演示 2/3 定义: 一个包含多种类型的对象
// =============================================
var person = {
    name: "张三",
    age: 25,
    skills: ["C++", "Qt", "JavaScript"]
};

api.log("已定义 person 对象: " + person.name + ", " + person.age + "岁");

// =============================================
// 为演示 5 定义: 返回嵌套对象的函数
// =============================================
function getReport() {
    api.log("JS 正在生成报告...");
    return {
        summary: {
            total: 270,
            average: 90.0,
            grade: "A"
        },
        items: [
            { name: "数学", score: 95 },
            { name: "物理", score: 88 },
            { name: "编程", score: 87 }
        ]
    };
}

// =============================================
// 为演示 6 定义: 处理 C++ 传来数据的函数
// =============================================
function processCppData(data) {
    api.log("JS 收到 C++ 数据: " + data.title);
    let sum = 0;
    for (let i = 0; i < data.values.length; i++) {
        sum += data.values[i];
        api.log("  values[" + i + "] = " + data.values[i]);
    }
    api.log("  总和 = " + sum);
    return "C++数据总和: " + sum;
}

api.log("Lesson 2 脚本加载完成，等待 C++ 调用...");
