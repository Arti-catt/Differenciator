#include "Library.h"

const char *s = "10*2+5*(20*4+100)+1$";
int p = 0;

int GetG();
int GetE();
int GetT();
int GetP();
int GetN();

int main()
{
    int val = GetG();
    printf("%d\n", val);
    return 0;
}

int GetG()
{
    p = 0;
    int val = GetE();
    assert(s[p] == '$');
    p++;
    return val;
}

int GetE()
{
    int val = GetT();
    while(s[p] == '+' || s[p] == '-') {
        int op = s[p];
        p++;
        int val2 = GetT();
        if (op == '+')
            val += val2;
        else
            val -= val2;
    }
    return val;
}

int GetT()
{
    int val = GetP();
    while(s[p] == '*' || s[p] == '/') {
        int op = s[p];
        p++;
        int val2 = GetP();
        if (op == '*')
            val *= val2;
        else
            val /= val2;
    }
    return val;
}

int GetP()
{
    int val = 0;
    if (s[p] == '(') {
        p++;
        val = GetE();
        assert(s[p] == ')');
        p++;
        return val;
    }
    return GetN();
}

int GetN()
{
    int val = 0;
    while ('0' <= s[p] && s[p] <= '9') {
        val = val * 10 + s[p] - '0';
        p++;
    }
    return val;
}