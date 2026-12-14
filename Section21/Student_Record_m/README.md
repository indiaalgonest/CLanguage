# Student Record Management System (multi-file)

Build with Make:   make        (run: ./student_records)
Run the tests:     make test
Sanitizer build:   make clean && make SANITIZE=1
Build with CMake:  cmake -S . -B build-cmake && cmake --build build-cmake

Files
  include/student.h   struct Student, shared data, operation prototypes
  include/input.h     safe input helpers
  include/storage.h   save and load prototypes
  src/main.c          menu loop
  src/student.c       add, display, search, update, delete
  src/storage.c       binary file save and load
  src/input.c         readLine, readInt, readFloat
  tests/run_tests.sh  scripted tests
