#include <stdio.h>

#define MAX_DEGREE 20

struct polynomial
{
    int degree;
    long coef[MAX_DEGREE + 1];
};

void clear_polynomial(struct polynomial *p)
{
    int i;

    p->degree = 0;
    for (i = 0; i <= MAX_DEGREE; i++)
    {
        p->coef[i] = 0;
    }
}

void set_term(struct polynomial *p, int exponent, long coefficient)
{
    if (exponent < 0 || exponent > MAX_DEGREE)
    {
        return;
    }
    p->coef[exponent] = coefficient;
    if (coefficient != 0 && exponent > p->degree)
    {
        p->degree = exponent;
    }
}

void add_polynomial(const struct polynomial *a,
                    const struct polynomial *b,
                    struct polynomial *result)
{
    int i;
    int degree;

    clear_polynomial(result);
    degree = a->degree > b->degree ? a->degree : b->degree;
    for (i = 0; i <= degree; i++)
    {
        result->coef[i] = a->coef[i] + b->coef[i];
    }
    while (degree > 0 && result->coef[degree] == 0)
    {
        degree--;
    }
    result->degree = degree;
}

void print_polynomial(const struct polynomial *p)
{
    int exponent;
    int first;
    long mag;

    first = 1;
    for (exponent = p->degree; exponent >= 0; exponent--)
    {
        if (p->coef[exponent] == 0)
        {
            continue;
        }
        if (!first)
        {
            putchar(p->coef[exponent] < 0 ? '-' : '+');
        }
        else if (p->coef[exponent] < 0)
        {
            putchar('-');
        }
        mag = p->coef[exponent] < 0 ? -p->coef[exponent] : p->coef[exponent];
        if (exponent == 0)
        {
            printf("%ld", mag);
        }
        else
        {
            if (mag != 1)
            {
                printf("%ld", mag);
            }
            putchar('x');
            if (exponent > 1)
            {
                printf("^%d", exponent);
            }
        }
        first = 0;
    }
    if (first)
    {
        putchar('0');
    }
    putchar('\n');
}

int main(void)
{
    struct polynomial p, q, sum;

    clear_polynomial(&p);
    clear_polynomial(&q);
    clear_polynomial(&sum);

    set_term(&p, 6, 8);
    set_term(&p, 5, 5);
    set_term(&p, 4, -10);
    set_term(&p, 2, 32);
    set_term(&p, 1, -1);
    set_term(&p, 0, 10);

    set_term(&q, 5, 7);
    set_term(&q, 4, 10);
    set_term(&q, 3, -20);
    set_term(&q, 2, -10);
    set_term(&q, 1, 1);

    add_polynomial(&p, &q, &sum);

    printf("P(x)=");
    print_polynomial(&p);
    printf("Q(x)=");
    print_polynomial(&q);
    printf("P(x)+Q(x)=");
    print_polynomial(&sum);

    return 0;
}
