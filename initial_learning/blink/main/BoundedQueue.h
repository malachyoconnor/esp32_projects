#pragma once
#include <algorithm>
#include <array>
#include <stdexcept>
#include <vector>

template<typename T, int max_queue_size>
class BoundedQueue {
public:
   BoundedQueue(std::initializer_list<T> init) {
      for (const auto &[i, val]: std::views::enumerate(init)) {
         if (i >= max_queue_size) break;
         underlying[i] = val;
         size_ += 1;
      }
   }

   void push(T val) {
      std::shift_right(underlying.begin(), underlying.end(), 1); // needs <algorithm>
      underlying[0] = std::move(val);
      if (size_ < max_queue_size) ++size_;
   }

   T front() {
      return underlying[0];
   }

   std::vector<T> to_vector() {
      return std::vector<T>(underlying.begin(), underlying.begin() + size_);
   }

   std::vector<T> rotated_view(int n) const {
      const int size = static_cast<int>(size_);
      const int shift = size == 0 ? 0 : (n % size + size) % size;

      return std::views::iota(0, size)
             | std::views::transform([this, size, shift](int i) -> const T & {
                return underlying[(i - shift + size) % size];
             })
             | std::ranges::to<std::vector>();
   }

   std::string string() {
      return "[" + (underlying | std::views::transform(&Colour::string) |
                    std::views::join_with(',') | std::ranges::to<std::string>()) + "]";
   }

private:
   std::size_t size_ = 0;
   std::array<T, max_queue_size> underlying;
};
