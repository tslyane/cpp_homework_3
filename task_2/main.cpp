// concepts:
//   Printable<T> - тип T можно вывести в ostream через <<
//   EqualityComparable<T> - у T есть operator==, возвращает bool
//   Pair<T1, T2> требует оба концепта для T1 и T2.
// пример, для которого Pair не скомпилируется:
//   Pair<std::vector<int>, int>, у vector<int> нет << в ostream
// свое дополнение:
//   change_second(new_second) возвращает новую пару с тем же first
//   и новым second. исходная пара не меняется.
//   пример: Pair<string,int>("Ivanov", 239).change_second(113)
//   выведет ("Ivanov", 113)

#include <concepts>
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

class LabError : public std::runtime_error {
 public:
  LabError(const std::string& message) : std::runtime_error(message) {}
};

class ParseError : public LabError {
 public:
  ParseError(const std::string& message) : LabError(message) {}
};

class RangeError : public LabError {
 public:
  RangeError(const std::string& message) : LabError(message) {}
};

class StateError : public LabError {
 public:
  StateError(const std::string& message) : LabError(message) {}
};

template <typename T>
concept Printable = requires(const T& a, std::ostream& os) {
  { os << a } -> std::same_as<std::ostream&>;
};

template <typename T>
concept EqualityComparable = requires(const T& a, const T& b) {
  { a == b } -> std::same_as<bool>;
};

template <typename T1, typename T2>
  requires(Printable<T1> && Printable<T2> && EqualityComparable<T1> &&
           EqualityComparable<T2>)
struct Pair {
 public:
  T1 first;
  T2 second;
  Pair(const T1& a, const T2& b) : first(a), second(b) {}
  bool operator==(const Pair& other) const {
    return first == other.first && second == other.second;
  }
  friend std::ostream& operator<<(std::ostream& os, const Pair& pair) {
    os << '(' << pair.first << ", " << pair.second << ')';
    return os;
  }
  Pair<T1, T2> change_second(const T2& new_second) const {
    return Pair<T1, T2>(first, new_second);
  }
};

void PutRoom(Pair<std::string, int>& room,
             std::vector<Pair<std::string, int>>& rooms) {
  rooms.push_back(room);
}

void PutCourse(Pair<int, std::string>& course,
               std::vector<Pair<int, std::string>>& courses) {
  courses.push_back(course);
}

void PrintRooms(const std::vector<Pair<std::string, int>>& rooms) {
  if (rooms.empty()) {
    std::cout << "(empty)\n";
  } else {
    for (const auto& room : rooms) {
      std::cout << room << ' ';
    }
    std::cout << '\n';
  }
}

void PrintCourses(const std::vector<Pair<int, std::string>>& courses) {
  if (courses.empty()) {
    std::cout << "(empty)\n";
  } else {
    for (const auto& course : courses) {
      std::cout << course << ' ';
    }
    std::cout << '\n';
  }
}

void FindRoom(const std::string& name,
              const std::vector<Pair<std::string, int>>& rooms) {
  for (const auto& room : rooms) {
    if (room.first == name) {
      std::cout << room << '\n';
      return;
    }
  }
  throw StateError("room not found");
}

void EqualRooms(const std::vector<Pair<std::string, int>>& rooms, int i,
                int j) {
  if (i < 0 || i >= (int)rooms.size() || j < 0 || j >= (int)rooms.size()) {
    throw RangeError("index out of range");
  }
  if (rooms[i] == rooms[j]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

void EqualCourses(const std::vector<Pair<int, std::string>>& courses, int i,
                  int j) {
  if (i < 0 || i >= (int)courses.size() || j < 0 || j >= (int)courses.size()) {
    throw RangeError("index out of range");
  }
  if (courses[i] == courses[j]) {
    std::cout << "equal\n";
  } else {
    std::cout << "not equal\n";
  }
}

void ChangeRoom(Pair<std::string, int>& room, int aud) {
  room = room.change_second(aud);
}

void ChangeCourse(Pair<int, std::string>& course, const std::string& title) {
  course = course.change_second(title);
}

int main() {
  std::vector<Pair<std::string, int>> rooms;
  std::vector<Pair<int, std::string>> courses;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream iss(line);
      std::string cmd;
      if (!(iss >> cmd)) continue;
      if (cmd == "quit")
        break;
      else if (cmd == "put") {
        iss >> cmd;
        if (cmd == "room") {
          std::string name;
          int aud;
          if (!(iss >> name >> aud)) {
            throw ParseError("put room: expected name and aud");
          }
          Pair<std::string, int> room(name, aud);
          PutRoom(room, rooms);
        } else if (cmd == "course") {
          int id;
          std::string title;
          if (!(iss >> id >> title)) {
            throw ParseError("put course: expected id and title");
          }
          Pair<int, std::string> course(id, title);
          PutCourse(course, courses);
        } else {
          throw ParseError("unknown put command");
        }
      } else if (cmd == "print") {
        iss >> cmd;
        if (cmd == "room") {
          PrintRooms(rooms);
        } else if (cmd == "course") {
          PrintCourses(courses);
        } else {
          throw ParseError("unknown print command");
        }
      } else if (cmd == "find") {
        iss >> cmd;
        if (cmd == "room") {
          std::string name;
          if (!(iss >> name)) {
            throw ParseError("find room: expected name");
          }
          FindRoom(name, rooms);
        } else {
          throw ParseError("unknown find command");
        }
      } else if (cmd == "eq") {
        iss >> cmd;
        int i, j;
        if (!(iss >> i >> j)) {
          throw ParseError("eq: expected two indices");
        }
        if (cmd == "room") {
          EqualRooms(rooms, i, j);
        } else if (cmd == "course") {
          EqualCourses(courses, i, j);
        } else {
          throw ParseError("unknown eq command");
        }
      } else if (cmd == "change") {
        iss >> cmd;
        if (cmd == "room") {
          int index, aud;
          if (!(iss >> index >> aud)) {
            throw ParseError("change room: expected index and aud");
          }
          if (index < 0 || index >= (int)rooms.size()) {
            throw RangeError("index out of range");
          }
          ChangeRoom(rooms[index], aud);
        } else if (cmd == "course") {
          int index;
          std::string title;
          if (!(iss >> index >> title)) {
            throw ParseError("change course: expected index and title");
          }
          if (index < 0 || index >= (int)courses.size()) {
            throw RangeError("index out of range");
          }
          ChangeCourse(courses[index], title);
        } else {
          throw ParseError("unknown change command");
        }
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
  return 0;
}
