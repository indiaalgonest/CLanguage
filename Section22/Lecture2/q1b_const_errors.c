int main(void) {
    int a = 10;
    int b = 20;
    const int *p1 = &a;
    int *const p2 = &a;
    const int *const p3 = &a;

    *p1 = 1;    /* error: value of p1 is locked   */
    p2 = &b;    /* error: pointer p2 is locked    */
    p3 = &b;    /* error: pointer p3 is locked    */
    *p3 = 2;    /* error: value of p3 is locked   */
    return 0;
}
