#ifndef KOMP_SOURCE_FILE_CPP_
#define KOMP_SOURCE_FILE_CPP_

#include <string>
#include <string_view>

namespace komp {
struct SourceFile {
  std::string_view filename;
  std::string content;
};
}  // namespace komp

#endif
