# C++ 课程设计模板（学生管理系统）

## 功能
- 学生信息增删改查
- CSV 文件持久化
- 命令行菜单交互

## 目录结构
- include/: 头文件
- src/: 源码
- data/: 数据文件

## 编译与运行
```bash
cmake -S . -B build
cmake --build build
./build/lwjiess
```

## 说明
- 数据默认保存在 data/students.csv
- 可扩展：按专业统计、排序、导入导出等