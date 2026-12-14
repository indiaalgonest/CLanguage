#!/bin/sh
# Usage: sh tests/run_tests.sh ./contact_manager
BIN=${1:-./contact_manager}
BIN=$(cd "$(dirname "$BIN")" && pwd)/$(basename "$BIN")
DIR=$(mktemp -d); cd "$DIR" || exit 1
pass=0; fail=0
check() {
    out=$(printf "$2" | "$BIN" 2>&1)
    if printf '%s' "$out" | grep -qF -- "$3"; then pass=$((pass+1)); echo "PASS  $1"
    else fail=$((fail+1)); echo "FAIL  $1  (expected: $3)"; fi
}
ADD1='1\nAsha Verma\n9876543210\nasha@example.com\n'
ADD2='1\nRavi Kumar\n+919812345678\nravi@mail.org\n'
check "empty display"        '2\n7\n'                              "No contacts found!"
check "add contact"          "${ADD1}7\n"                          "Contact added successfully!"
check "table display"        "${ADD1}2\n7\n"                       "Total contacts: 1"
check "empty name"           '1\n\n7\n'                            "Name cannot be empty!"
check "invalid phone"        '1\nA\n12ab\n7\n'                     "Invalid phone number!"
check "invalid email"        '1\nA\n123\nnoatsign\n7\n'            "Invalid email address!"
check "duplicate phone"      "${ADD1}1\nB\n9876543210\n7\n"        "already exists"
check "search name partial"  "${ADD1}${ADD2}3\n1\nKUM\n7\n"        "Ravi Kumar"
check "search phone"         "${ADD1}${ADD2}3\n2\n9876\n7\n"       "Asha Verma"
check "search none"          "${ADD1}3\n1\nzzz\n7\n"               "No matching contact found!"
check "delete cancelled"     "${ADD1}4\n9876543210\nn\n7\nn\n"     "Delete cancelled."
check "delete confirmed"     "${ADD1}4\n9876543210\ny\n7\nn\n"     "Contact deleted successfully!"
check "delete missing"       "${ADD1}4\n111\n7\nn\n"               "Contact not found!"
check "delete empty list"    '4\n7\n'                              "No contacts available to delete!"
check "exit asks to save"    "${ADD1}7\nn\n"                       "unsaved changes"
rm -f contacts.dat
printf "${ADD1}${ADD2}5\n7\n" | "$BIN" >/dev/null
check "persistence"          '2\n7\n'                              "Ravi Kumar"
check "load on startup"      '7\n'                                 "Loaded 2 contact(s)"
python3 -c "
import struct;open('contacts.dat','wb').write(struct.pack('i',5000)+b'\\x01'*115)"
check "damaged file"         '2\n7\n'                              "Data file is damaged."
rm -rf "$DIR"
echo "Passed: $pass  Failed: $fail"
[ "$fail" -eq 0 ]
