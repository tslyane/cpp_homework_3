// Своя команда - best, возвращает список id с максимальным score в том же
// формате, что и list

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

struct Record {
  int id;
  int score;
};

void Add(std::vector<Record>& journal, std::istringstream& iss) {
  Record rec;
  if (!(iss >> rec.id >> rec.score)) {
    throw ParseError("add: expected id and score");
  }
  if (rec.score < 0 || rec.score > 10) {
    throw RangeError("score out of range");
  }
  journal.push_back(rec);
}

void Undo(std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError("nothing to undo");
  }
  journal.pop_back();
}

void List(std::vector<Record>& journal) {
  if (journal.empty()) {
    std::cout << "(empty)\n";
  } else {
    for (int i = 0; i < journal.size(); i++) {
      std::cout << journal[i].id << ':' << journal[i].score << ' ';
    }
    std::cout << '\n';
  }
}

void Best(const std::vector<Record>& journal) {
  if (journal.empty()) {
    throw StateError("journal is empty");
  }
  int max_score = journal[0].score;
  for (size_t i = 1; i < journal.size(); ++i) {
    if (journal[i].score > max_score) {
      max_score = journal[i].score;
    }
  }
  for (size_t i = 0; i < journal.size(); ++i) {
    if (journal[i].score == max_score) {
      std::cout << journal[i].id << ':' << journal[i].score << ' ';
    }
  }
  std::cout << '\n';
}

int main() {
  std::vector<Record> journal;
  std::string line;

  while (std::getline(std::cin, line)) {
    try {
      std::istringstream iss(line);
      std::string cmd;
      if (!(iss >> cmd)) continue;
      if (cmd == "stop")
        break;
      else if (cmd == "add") {
        Add(journal, iss);
      } else if (cmd == "undo") {
        Undo(journal);
      } else if (cmd == "list") {
        List(journal);
      } else if (cmd == "best") {
        Best(journal);
      } else {
        throw ParseError("unknown command");
      }
    } catch (const LabError& e) {
      std::cout << "error: " << e.what() << '\n';
    }
  }
  return 0;
}
