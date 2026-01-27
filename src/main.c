#include "dodo.h"
#include <stdio.h>

extern DoDoError compile_and_run_dodo(const char*);

int main(void) {
    const char *src =
        "<brut>\n"
        "  // user intent\n"
        "</brut>\n"
        "<well>\n"
        "  fn main() -> Unit {\n"
        "    return 0;\n"
        "  }\n"
        "</well>\n"
        "<corrected>\n"
        "  fn main() -> Unit {\n"
        "    return 0;\n"
        "  }\n"
        "</corrected>\n";

    compile_and_run_dodo(src);
    return 0;
}
