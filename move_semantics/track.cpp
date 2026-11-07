#include <cstddef>
#include <iostream>
#include <utility>

class TrackedBuffer {
private:
  std::size_t size_;
  int *data_;

public:
  explicit TrackedBuffer(std::size_t size = 0)
      : size_(size), data_(size > 0 ? new int[size]{} : nullptr) {
    std::cout << "[Construct]       Stack obj: " << this
              << " | Allocated Heap: " << static_cast<void *>(data_) << " ("
              << size_ << " ints)\n";
  }

  std::size_t size() { return this->size_; }

  ~TrackedBuffer() noexcept {
    std::cout << "[Destruct]        Stack obj: " << this
              << " | Freeing Heap:   " << static_cast<void *>(data_) << "\n";
    delete[] data_; // Note: delete[] nullptr is guaranteed by ISO C++ to be a
                    // safe no-op
  }

  TrackedBuffer(const TrackedBuffer &other)
      : size_(other.size_),
        data_(other.size_ > 0 ? new int[other.size_] : nullptr) {
    std::copy(other.data_, other.data_ + size_, data_);
    std::cout << "[Copy Construct]  Stack obj: " << this
              << " | Deep-copied from " << &other
              << " (Old Heap: " << static_cast<void *>(other.data_)
              << " -> New Heap: " << static_cast<void *>(data_) << ")\n";
  }

  TrackedBuffer &operator=(const TrackedBuffer &other) {
    std::cout << "[Copy Assign]     Stack obj: " << this << " <= " << &other
              << "\n";

    // Crucial Step A: Guard against self-assignment (e.g., a = a;)
    if (this == &other) {
      return *this;
    }

    // Crucial Step B: Allocate new memory BEFORE deleting old memory
    // (Strong Exception Guarantee: if 'new' throws bad_alloc, 'this' isn't
    // corrupted)
    int *new_data = (other.size_ > 0) ? new int[other.size_] : nullptr;
    std::copy(other.data_, other.data_ + other.size_, new_data);

    // Crucial Step C: Free the old resource we previously owned
    std::cout << "  -> Freeing old heap target: " << static_cast<void *>(data_)
              << "\n";
    delete[] data_;

    // Crucial Step D: Update state to point to the new heap buffer
    size_ = other.size_;
    data_ = new_data;

    return *this;
  }

  TrackedBuffer(TrackedBuffer &&other) noexcept
      : size_(std::exchange(other.size_, 0)),
        data_(std::exchange(
            other.data_,
            nullptr)) // Steals pointer AND sets other.data_ = nullptr
  {
    std::cout << "[Move Construct]  Stack obj: " << this
              << " | Stole Heap:     " << static_cast<void *>(data_) << " from "
              << &other << " (source is now nullptr)\n";
  }

  TrackedBuffer &operator=(TrackedBuffer &&other) noexcept {
    std::cout << "[Move Assign]     Stack obj: " << this << " <= " << &other
              << "\n";

    if (this == &other) {
      return *this;
    }

    // Crucial Step A: Free whatever heap memory THIS object was already holding
    std::cout << "  -> Freeing old heap target: " << static_cast<void *>(data_)
              << "\n";
    delete[] data_;

    // Crucial Step B: Steal 'other's pointer and nullify 'other'
    size_ = std::exchange(other.size_, 0);
    data_ = std::exchange(other.data_, nullptr);

    std::cout << "  -> Stole Heap: " << static_cast<void *>(data_) << " from "
              << &other << "\n";
    return *this;
  }
};

int main() {
  TrackedBuffer a(100);
  TrackedBuffer b = a;

  TrackedBuffer c = std::move(a);

  std::cout << a.size() << "\n";
  std::cout << c.size() << "\n";

  b = std::move(a);
}
