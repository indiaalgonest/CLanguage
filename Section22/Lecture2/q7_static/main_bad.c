void visible(void);
void helper(void);

int main(void) {
    visible();
    helper();          /* ERROR: helper is static in a.c */
    return 0;
}
