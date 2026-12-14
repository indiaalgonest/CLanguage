#!/bin/sh
# Simple scripted tests. Usage: sh tests/run_tests.sh ./student_records
BIN=${1:-./student_records}
DIR=$(mktemp -d)
cd "$DIR" || exit 1
BIN=$(cd - >/dev/null && cd "$(dirname "$BIN")" && pwd)/$(basename "$BIN")
pass=0; fail=0

check() {   # name, input, expected text
    out=$(printf "$2" | "$BIN" 2>&1)
    if printf '%s' "$out" | grep -qF -- "$3"; then
        pass=$((pass+1)); echo "PASS  $1"
    else
        fail=$((fail+1)); echo "FAIL  $1  (expected: $3)"
    fi
}

rm -f students.dat
check "empty display"        '2\n7\n'                                   "No records found!"
check "add student"          '1\n101\nAsha Verma\n88.5\n7\n'            "Student added successfully!"
check "table display"        '1\n101\nAsha Verma\n88.5\n2\n7\n'         "Total students: 1"
check "duplicate roll"       '1\n5\nA\n50\n1\n5\n7\n'                   "Roll 5 already exists!"
check "marks validation"     '1\n9\nZed\n150\n80\n7\n'                  "Marks must be between 0 and 100."
check "empty name"           '1\n9\n\n7\n'                              "Name cannot be empty!"
check "bad roll text"        '1\nx\n7\n'                                "Please enter a whole number."
check "search found"         '1\n1\nA\n10\n3\n1\n7\n'                   "Student Found!"
check "search missing"       '1\n1\nA\n10\n3\n99\n7\n'                  "Student with Roll 99 not found!"
check "update"               '1\n1\nA\n10\n4\n1\nAlpha\n99\n3\n1\n7\n'  "Name  : Alpha"
check "delete cancelled"     '1\n1\nA\n10\n5\n1\nn\n7\n'                "Delete cancelled."
check "delete confirmed"     '1\n1\nA\n10\n5\n1\ny\n7\n'                "Student deleted successfully!"
check "delete empty list"    '5\n7\n'                                   "No records available to delete!"
rm -f students.dat
printf '1\n101\nAsha Verma\n88.5\n6\n7\n' | "$BIN" >/dev/null
check "persistence"          '2\n7\n'                                   "Asha Verma"
python3 -c "
import struct;open('students.dat','wb').write(struct.pack('i',5000)+b'\\x01'*60)" 2>/dev/null
check "damaged file"         '2\n7\n'                                   "Data file is damaged."
rm -rf "$DIR"
echo "Passed: $pass  Failed: $fail"
[ "$fail" -eq 0 ]
