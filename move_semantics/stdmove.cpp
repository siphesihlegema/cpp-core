#include <cstdio>
#include <cstring>

#include <utility> // for std::move

class String {
public:
  String() = default;

  String(const char *string) {
    std::printf("created!\n");
    m_Size = std::strlen(string);
    m_Data = new char[m_Size];
    std::memcpy(m_Data, string, m_Size);
  }

  String(const String &other) {
    std::printf("copied!\n");
    m_Size = other.m_Size;
    m_Data = new char[m_Size];
    std::memcpy(m_Data, other.m_Data, m_Size);
  }

  String(String &&other) noexcept {
    std::printf("moved!\n");
    m_Size = other.m_Size;
    m_Data = other.m_Data;

    other.m_Data = nullptr;
    other.m_Size = 0;
  }

  // Delete assignment operators if unused, or implement them to satisfy Rule of
  // Five
  String &operator=(const String &) = delete;
  String &operator=(String &&) = delete;

  ~String() {
    std::printf("destroyed!\n");
    delete[] m_Data; // Fixed: array delete[]
  }

  void Print() const {
    for (std::size_t i = 0; i < m_Size; i++) {
      std::printf("%c", m_Data[i]);
    }
    std::printf("\n");
  }

private:
  char *m_Data = nullptr; // Fixed: safe default initialization
  std::size_t m_Size = 0; // Fixed: matches std::strlen return type
};

class Entity {
public:
  Entity(const String &name) : m_Name(name) {}

  // Fixed: non-const rvalue reference + std::move
  Entity(String &&name) : m_Name(std::move(name)) {}

  void PrintName() const { m_Name.Print(); }

private:
  String m_Name;
};

int main() {
  Entity entity(String("Sphere"));
  entity.PrintName();

  String string = "Hello";
  String dest = std::move(string);
}
