// copy-and-swap: operator=(const Draft& other) создаём копию other в tmp,
//                меняем self с tmp через Swap, tmp умирает и освобождает старый
//                буфер
// move-and-swap: operator=(Draft&& other) noexcept - перемещаем other в tmp,
//                меняемся с tmp через Swap, tmp умирает
// move a a: сохраняет прежнее содержимое (данные уходят в tmp и возвращаются
//                обратно)

#include <cstring>
#include <exception>
#include <iostream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

class LabError : public std::runtime_error {
 public:
  LabError(const std::string& message) : std::runtime_error(message) {}
};

class ParseError : public LabError {
 public:
  ParseError(const std::string& message) : LabError(message) {}
};

class StateError : public LabError {
 public:
  StateError(const std::string& message) : LabError(message) {}
};

class Draft {
  char* data = nullptr;
  size_t size = 0;
  size_t capacity = 0;

 public:
  Draft() = default;

  ~Draft() { delete[] data; }

  Draft(const Draft& other)
      : data(nullptr), size(other.size), capacity(other.capacity) {
    if (other.data) {
      data = new char[capacity];
      memcpy(data, other.data, size);
    }
  }

  Draft(Draft&& other) noexcept
      : data(other.data), size(other.size), capacity(other.capacity) {
    other.data = nullptr;
    other.size = 0;
    other.capacity = 0;
  }

  void Swap(Draft& other) noexcept {
    std::swap(data, other.data);
    std::swap(size, other.size);
    std::swap(capacity, other.capacity);
  }

  Draft& operator=(const Draft& other) {
    Draft tmp(other);
    Swap(tmp);
    return *this;
  }

  Draft& operator=(Draft&& other) noexcept {
    Draft tmp(std::move(other));
    Swap(tmp);
    return *this;
  }

  void Append(const char* str) {
    size_t len = strlen(str);
    if (size + len > capacity) {
      capacity = (size + len) * 2;
      char* new_data = new char[capacity];
      if (data) {
        memcpy(new_data, data, size);
        delete[] data;
      }
      data = new_data;
    }
    memcpy(data + size, str, len);
    size += len;
  }
  void Append(const std::string& s) { Append(s.c_str()); }

  void Clear() { size = 0; }

  friend std::ostream& operator<<(std::ostream& os, const Draft& d) {
    if (d.size == 0) {
      os << "(empty)";
      return os;
    }
    return os.write(d.data, d.size);
  }
};

int main() {
  std::map<std::string, Draft> drafts;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream iss(line);
      std::string cmd;
      if (!(iss >> cmd)) {
        continue;
      } else if (cmd == "quit") {
        break;
      } else if (cmd == "new") {
        std::string name;
        if (!(iss >> name)) {
          throw ParseError("new: expected name of file");
        }
        drafts[name].Clear();
      } else if (cmd == "append") {
        std::string name;
        std::string text;
        if (!(iss >> name >> text)) {
          throw ParseError("append: expected name and text");
        }
        auto it = drafts.find(name);
        if (it == drafts.end()) {
          throw StateError("file not found");
        } else {
          Draft& draft = it->second;
          draft.Append(text);
        }
      } else if (cmd == "copy") {
        std::string dst;
        std::string src;
        if (!(iss >> dst >> src)) {
          throw ParseError("copy: expected dst and src");
        }
        auto it_dst = drafts.find(dst);
        if (it_dst == drafts.end()) {
          throw StateError("dst not found");
        }
        auto it_src = drafts.find(src);
        if (it_src == drafts.end()) {
          throw StateError("src not found");
        }
        it_dst->second = it_src->second;
      } else if (cmd == "move") {
        std::string dst;
        std::string src;
        if (!(iss >> dst >> src)) {
          throw ParseError("move: expected dst and src");
        }
        auto it_dst = drafts.find(dst);
        if (it_dst == drafts.end()) {
          throw StateError("dst not found");
        }
        auto it_src = drafts.find(src);
        if (it_src == drafts.end()) {
          throw StateError("srt not found");
        }
        it_dst->second = std::move(it_src->second);
      } else if (cmd == "show") {
        std::string name;
        if (!(iss >> name)) {
          throw ParseError("show: expected name");
        }
        auto it = drafts.find(name);
        if (it == drafts.end()) {
          throw StateError("name not found");
        }
        std::cout << it->second << '\n';
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
  return 0;
}