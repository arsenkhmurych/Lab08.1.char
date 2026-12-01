// Lab_8_1_cstr.cpp
// Лабораторна робота № 8.1, варіант 29 (стандартні функції C для char[])
// Дано літерний рядок, який містить послідовність символів s[0], ..., s[n], ...
// 1. Вияснити, чи є серед цих символів четвірка сусідніх однакових символів.
// 2. Замінити кожну четвірку сусідніх однакових символів парою зірочок "**".
#define _CRT_SECURE_NO_WARNINGS
#include <iostream>
#include <cstring>
using namespace std;

// Довжина групи однакових символів, що починається з *p.
// strspn рахує, скільки символів поспіль належить множині {*p}.
size_t RunLength(const char* p)
{
    char set[2] = { *p, '\0' };
    return strspn(p, set);
}

// Повертає true, якщо в рядку s є четвірка сусідніх однакових символів
bool HasFourEqual(const char* s)
{
    const char* p = s;
    while (*p != '\0')
    {
        size_t run = RunLength(p);
        if (run >= 4)
            return true;
        p += run;               // перейти до наступної групи
    }
    return false;
}

// Записує в dest копію рядка s, в якій кожну четвірку сусідніх
// однакових символів замінено на "**". Повертає dest.
// dest має вміщати не менше strlen(s) + 1 символів.
char* Change(char* dest, const char* s)
{
    const char* p = s;
    dest[0] = '\0';
    while (*p != '\0')
    {
        size_t run = RunLength(p);
        for (size_t k = 0; k < run / 4; k++)
            strcat(dest, "**");         // кожна четвірка -> "**"
        strncat(dest, p, run % 4);      // решта символів групи
        p += run;
    }
    return dest;
}

int main()
{
    char str[101];
    cout << "Enter string:" << endl;
    cin.getline(str, 100);

    if (HasFourEqual(str))
        cout << "String contains four equal neighbouring characters" << endl;
    else
        cout << "String does not contain four equal neighbouring characters" << endl;

    char dest[101];
    char* result = Change(dest, str);
    cout << "Modified string (param) : " << dest << endl;
    cout << "Modified string (result): " << result << endl;
    return 0;
}
