#include <iostream>
#include <string>
#include <utility>

void target(std::string &s) {
  std::string local_copy = s; // Allocates new heap memory, copies chars
}

// 2: Rvalue overload (moves data by stealing the internal heap pointer)
void target(std::string &&s) {
  std::string stolen = std::move(s); // Calls std::string move constructor
}

template <typename T> void bad_wrapper(T &&arg) {
  // BUG: Unconditional cast to rvalue
  target(std::move(arg));
}

int main() {
  std::string my_str = "Important Data Located On The Heap";

  // Caller passes an lvalue. Caller expects 'my_str' to remain intact.
  bad_wrapper(my_str);

  // BUG MANIFESTS HERE: 'my_str' is now empty ("")!
  std::cout << "After wrapper: " << my_str << "\n";
}
