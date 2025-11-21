
struct ts1 { };

extern void pf(char *msg, ...)
  __attribute__((format (printf, 1, 2)))
  __attribute__((format_extend (1, 2, "pi", int *, "pt", struct ts1 *)));


static void test(void) {
  struct ts1 ts1;
  int i;
  
  pf("%pi", &i);
  pf("%pt", &ts1);
  pf("%pi %pt", &i, &ts1);
  
  pf("%pi", &ts1);
  pf("%pt", &i);
  pf("%pi %pt", &ts1, &i);
}

/*
 * check-name: variadic formatting test position checking types
 * check-command: sparse -Wformat $file
 * check-known-to-fail
 *
 * check-error-start
 * check-error-end
 *
 */
