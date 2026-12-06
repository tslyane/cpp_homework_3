// ресурс - lab-printer, своё расширение - метод Rename (переименовать ресурс)
// и IsFree (проверить что свободен)
// при исключении released печатает деструктор до error из catch

#include <iostream>
#include <stdexcept>
#include <string>

class LabError : public std::runtime_error {
 public:
  LabError(const std::string& message) : std::runtime_error(message) {}
};

class LabLock {
  std::string name_;
  static int active_count_;

 public:
  LabLock(const std::string& name) : name_(name) {
    active_count_++;
    std::cout << "acquired " << name_ << '\n';
  }

  ~LabLock() {
    active_count_--;
    std::cout << "released " << name_ << '\n';
  }

  LabLock(const LabLock&) = delete;
  LabLock& operator=(const LabLock&) = delete;

  void Use() const { std::cout << "using " << name_ << '\n'; }

  void Rename(const std::string& new_name) { name_ = new_name; }

  static bool IsFree() { return active_count_ == 0; }
};

int LabLock::active_count_ = 0;

int main() {
  // нормальный сценарий
  {
    LabLock lock("lab-printer");
    lock.Use();
  }
  if (LabLock::IsFree()) std::cout << "free\n";

  // аварийный сценарий
  try {
    LabLock lock("lab-printer");
    throw LabError("simulated failure");
  } catch (const LabError& e) {
    std::cout << "error: " << e.what() << '\n';
  }
  if (LabLock::IsFree()) std::cout << "free\n";

  // демонстрация Rename
  {
    LabLock lock("lab-printer");
    lock.Rename("lab-scanner");
    lock.Use();
  }
  if (LabLock::IsFree()) std::cout << "free\n";

  return 0;
}