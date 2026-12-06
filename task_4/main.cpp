// своя команда filter_priority, оставляет заявки с priority >= min_prior
// через лямбду с захватом [min_prior], т.к. это читается из ввода

#include <algorithm>
#include <cstring>
#include <exception>
#include <functional>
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

class StateError : public LabError {
 public:
  StateError(const std::string& message) : LabError(message) {}
};

struct Request {
  int id;
  int course;
  int priority;
};

struct IsCourse {
  int course_;
  IsCourse(int c) : course_(c) {}
  bool operator()(const Request& r) const { return r.course != course_; }
};

void ApplyFilter(std::vector<Request>& v,
                 std::function<bool(const Request&)> pred) {
  v.erase(std::remove_if(v.begin(), v.end(), pred), v.end());
}

void Print(const std::vector<Request>& v) {
  if (v.empty()) {
    std::cout << "(empty)\n";
  } else {
    for (const auto& request : v) {
      std::cout << request.id << ':' << request.course << ':'
                << request.priority << ' ';
    }
    std::cout << '\n';
  }
}

int main() {
  std::vector<Request> requests;
  std::string line;
  while (std::getline(std::cin, line)) {
    try {
      std::istringstream iss(line);
      std::string cmd;
      if (!(iss >> cmd)) {
        continue;
      } else if (cmd == "quit") {
        break;
      } else if (cmd == "add") {
        int id;
        int course;
        int priority;
        if (!(iss >> id >> course >> priority)) {
          throw ParseError("add: expected id, course, priority");
        }
        requests.push_back({id, course, priority});
      } else if (cmd == "print") {
        Print(requests);
      } else if (cmd == "filter_course") {
        int course;
        if (!(iss >> course)) {
          throw ParseError("filter_course: expected course");
        }
        ApplyFilter(requests, IsCourse(course));
      } else if (cmd == "sort_priority") {
        std::sort(requests.begin(), requests.end(),
                  [](const Request& a, const Request& b) {
                    return a.priority > b.priority;
                  });
      } else if (cmd == "filter_priority") {
        int min_prior;
        if (!(iss >> min_prior)) {
          throw ParseError("filter_priority: expected min_prior");
        }
        ApplyFilter(requests, [min_prior](const Request& a) {
          return a.priority < min_prior;
        });
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
  return 0;
}