#include "app.hpp"

#include <algorithm>
#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>

namespace {
void clear_input() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

int read_int(const std::string &prompt) {
    while (true) {
        std::cout << prompt;
        int value = 0;
        if (std::cin >> value) {
            clear_input();
            return value;
        }
        clear_input();
        std::cout << "输入无效，请重试。\n";
    }
}

double read_double(const std::string &prompt) {
    while (true) {
        std::cout << prompt;
        double value = 0.0;
        if (std::cin >> value) {
            clear_input();
            return value;
        }
        clear_input();
        std::cout << "输入无效，请重试。\n";
    }
}

std::string read_line(const std::string &prompt) {
    std::cout << prompt;
    std::string value;
    std::getline(std::cin, value);
    return value;
}
} // namespace

void App::run() {
    load();

    bool running = true;
    while (running) {
        show_menu();
        int choice = read_int("请选择操作：");
        switch (choice) {
        case 1:
            list_students();
            break;
        case 2:
            add_student();
            break;
        case 3:
            update_student();
            break;
        case 4:
            remove_student();
            break;
        case 5:
            find_student();
            break;
        case 0:
            save();
            running = false;
            break;
        default:
            std::cout << "无效选项，请重试。\n";
            break;
        }
    }
}

void App::load() {
    students_.clear();

    const std::string path = data_file_path();
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());

    std::ifstream file(path);
    if (!file) {
        std::ofstream init_file(path);
        init_file << "id,name,major,gpa\n";
        return;
    }

    std::string line;
    bool first = true;
    while (std::getline(file, line)) {
        if (first) {
            first = false;
            continue;
        }
        if (line.empty()) {
            continue;
        }
        Student student;
        if (parse_line(line, student)) {
            students_.push_back(student);
        }
    }
}

void App::save() const {
    const std::string path = data_file_path();
    std::filesystem::create_directories(std::filesystem::path(path).parent_path());

    std::ofstream file(path, std::ios::trunc);
    file << "id,name,major,gpa\n";
    for (const auto &student : students_) {
        file << to_line(student) << "\n";
    }
}

void App::show_menu() const {
    std::cout << "\n===== 学生管理系统 =====\n"
              << "1. 查看全部\n"
              << "2. 添加学生\n"
              << "3. 修改学生\n"
              << "4. 删除学生\n"
              << "5. 查找学生\n"
              << "0. 保存并退出\n";
}

void App::list_students() const {
    if (students_.empty()) {
        std::cout << "当前没有学生记录。\n";
        return;
    }

    std::cout << std::left << std::setw(6) << "ID" << std::setw(16) << "姓名"
              << std::setw(16) << "专业" << std::setw(6) << "GPA" << "\n";
    for (const auto &student : students_) {
        std::cout << std::left << std::setw(6) << student.id << std::setw(16) << student.name
                  << std::setw(16) << student.major << std::setw(6) << std::fixed
                  << std::setprecision(2) << student.gpa << "\n";
    }
}

void App::add_student() {
    Student student;
    student.id = read_int("学号：");
    student.name = read_line("姓名：");
    student.major = read_line("专业：");
    student.gpa = read_double("GPA：");

    for (const auto &existing : students_) {
        if (existing.id == student.id) {
            std::cout << "学号已存在，添加失败。\n";
            return;
        }
    }

    students_.push_back(student);
    std::cout << "添加成功。\n";
}

void App::update_student() {
    if (students_.empty()) {
        std::cout << "当前没有学生记录。\n";
        return;
    }

    int id = read_int("请输入要修改的学号：");
    for (auto &student : students_) {
        if (student.id == id) {
            student.name = read_line("新姓名：");
            student.major = read_line("新专业：");
            student.gpa = read_double("新GPA：");
            std::cout << "修改成功。\n";
            return;
        }
    }
    std::cout << "未找到该学号。\n";
}

void App::remove_student() {
    if (students_.empty()) {
        std::cout << "当前没有学生记录。\n";
        return;
    }

    int id = read_int("请输入要删除的学号：");
    auto it = std::remove_if(students_.begin(), students_.end(), [id](const Student &student) {
        return student.id == id;
    });

    if (it == students_.end()) {
        std::cout << "未找到该学号。\n";
        return;
    }

    students_.erase(it, students_.end());
    std::cout << "删除成功。\n";
}

void App::find_student() const {
    if (students_.empty()) {
        std::cout << "当前没有学生记录。\n";
        return;
    }

    int id = read_int("请输入要查找的学号：");
    for (const auto &student : students_) {
        if (student.id == id) {
            std::cout << "学号：" << student.id << "\n"
                      << "姓名：" << student.name << "\n"
                      << "专业：" << student.major << "\n"
                      << "GPA：" << std::fixed << std::setprecision(2) << student.gpa << "\n";
            return;
        }
    }
    std::cout << "未找到该学号。\n";
}

std::string App::data_file_path() {
    return "data/students.csv";
}

bool App::parse_line(const std::string &line, Student &out) {
    std::stringstream ss(line);
    std::string token;

    if (!std::getline(ss, token, ',')) {
        return false;
    }
    try {
        out.id = std::stoi(token);
    } catch (const std::exception &) {
        return false;
    }

    if (!std::getline(ss, out.name, ',')) {
        return false;
    }
    if (!std::getline(ss, out.major, ',')) {
        return false;
    }
    if (!std::getline(ss, token, ',')) {
        return false;
    }

    try {
        out.gpa = std::stod(token);
    } catch (const std::exception &) {
        return false;
    }

    return true;
}

std::string App::to_line(const Student &student) {
    std::ostringstream oss;
    oss << student.id << ',' << student.name << ',' << student.major << ',' << std::fixed
        << std::setprecision(2) << student.gpa;
    return oss.str();
}
