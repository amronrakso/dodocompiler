#include "dodo.h"
#include <string.h>
#include <stdlib.h>

static Zone *extract_zone(const char *input, const char *name) {
    char open[64], close[64];
    snprintf(open, sizeof(open), "<%s>", name);
    snprintf(close, sizeof(close), "</%s>", name);

    const char *start = strstr(input, open);
    if (!start) return NULL;

    const char *end = strstr(input, close);
    if (!end) return NULL;

    start += strlen(open);
    size_t len = (size_t)(end - start);

    Zone *z = malloc(sizeof(Zone));
    z->raw = malloc(len + 1);
    memcpy(z->raw, start, len);
    z->raw[len] = '\0';
    return z;
}

static int validate_markup_structure(const char *input) {
    const char *corr = strstr(input, "<corrected>");
    const char *corr_end = strstr(input, "</corrected>");
    if (!corr || !corr_end) return 0;

    const char *after = corr_end + strlen("</corrected>");
    if (strstr(after, "<brut>") ||
        strstr(after, "<bad>") ||
        strstr(after, "<firstthrow>") ||
        strstr(after, "<well>") ||
        strstr(after, "<corrected>"))
        return 0;

    return 1;
}

DoDoError parse_dodo_markup(const char *input, DoDoFile *out) {
    memset(out, 0, sizeof(*out));

    out->brut       = extract_zone(input, "brut");
    out->bad        = extract_zone(input, "bad");
    out->firstthrow = extract_zone(input, "firstthrow");
    out->well       = extract_zone(input, "well");
    out->corrected  = extract_zone(input, "corrected");

    if (!out->corrected) return DODO_ERR_STRUCTURE;
    if (!validate_markup_structure(input)) return DODO_ERR_STRUCTURE;

    return DODO_OK;
}
