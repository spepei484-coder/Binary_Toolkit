#include "binary_toolkit/file_reader.h"


_file_reader::_file_reader(const std::filesystem::path &path) : path_(path) {
file_.open(path, std::ios::binary);
if (!file_)
    throw std::runtime_error("Не удалось открыть файл");
}
void _file_reader::close() {
file_.close();
}
bool _file_reader::is_open() const {
return file_.is_open();
}
std::uintmax_t _file_reader::size() {
std::streampos old_position(position());
std::uintmax_t sizef;
if (!file_.seekg(0, std::ios::end)) {
    throw std::runtime_error("Ошибка seekg()");
}
std::streampos t = file_.tellg();
if (t != std::streampos(-1)) {
    sizef = t;
} else {
    throw std::runtime_error("Ошибка tellg()");
}
if (!file_.seekg(old_position)) {
    throw std::runtime_error("Ошибка seekg(()");
}
return sizef;
}
void _file_reader::seek(std::uintmax_t position) {
if (!file_.seekg(position)) {
    throw std::runtime_error("Ошибка seekg()");
}
}
std::streampos _file_reader::position() {
std::streampos t = file_.tellg();
if (t != std::streampos(-1)) {
    return t;
} else {
    throw std::runtime_error("Ошибка tellg()");
}
}
std::ifstream& _file_reader::file() {
return file_;
}
     

