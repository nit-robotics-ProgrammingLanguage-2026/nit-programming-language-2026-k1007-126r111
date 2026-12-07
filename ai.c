
#include <stdio.h>
#include <stdlib.h>

#define MAX_RECORDS 20

typedef struct {
    int id;
    int score;
} Record;

static int compare(const void *lhs, const void *rhs)
{
    const Record *const a = lhs;
    const Record *const b = rhs;

    return a->score != b->score
        ? (a->score < b->score) - (a->score > b->score)
        : (a->id > b->id) - (a->id < b->id);
}

static int read_records(Record *first, size_t count)
{
    for (Record *p = first; p != first + count; ++p) {
        if (scanf("%d%d", &p->id, &p->score) != 2)
            return 0;
    }

    return 1;
}

static void print_records(const Record *first, size_t count)
{
    for (const Record *p = first; p != first + count; ++p)
        printf("%d:%d\n", p->id, p->score);
}

int main(void)
{
    int n;
    Record records[MAX_RECORDS];

    if (scanf("%d", &n) != 1 || n < 1 || n > MAX_RECORDS)
        return EXIT_FAILURE;

    const size_t count = (size_t)n;

    if (!read_records(records, count))
        return EXIT_FAILURE;

    qsort(records, count, sizeof *records, compare);

    print_records(records, count);

    return EXIT_SUCCESS;
}
