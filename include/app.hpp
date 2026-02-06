#ifndef LWJIESS_APP_HPP
#define LWJIESS_APP_HPP

#include <string>
#include <vector>

struct Student {
    int id = 0;
    std::string name;
    std::string major;
    double gpa = 0.0;
};

class App {
public:
    void run();

private:
    std::vector<Student> students_;

    void load();
    void save() const;

    void show_menu() const;
    void list_students() const;
    void add_student();
    void update_student();
    void remove_student();
    void find_student() const;

    static std::string data_file_path();
    static bool parse_line(const std::string &line, Student &out);
    static std::string to_line(const Student &student);
};

#endif
