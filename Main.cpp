/*
 * @author: YuZhangWang
 * @date: 2022-06-18 12:05:35
 * @link: https://yuzhang.wang/
 */

#include <iostream>

using namespace std;
#define INITLISTSIZE 100
#define INCREMENT 10

class Sqlist
{
public:
    int* Elem;
    int Listsize;
    int Length;

public:
    Sqlist();

    void Initlistn(int N);

    void Print();

    void Inserlist(int Pos, int E);

    void Deletelist(int Pos, int& E);

    int Search(int X);

    void Turnlist();
};

Sqlist::Sqlist()
{
    Elem = new int[INITLISTSIZE];
    Listsize = INITLISTSIZE;
    Length = 0;
}

void Sqlist::Initlistn(int N)
{
    for (int I = 0; I < N; I++)
    {
        cin >> Elem[I];
    }
    Length = N;
}

void Sqlist::Print()
{
    for (int I = 0; I < Length; I++)
    {
        cout << Elem[I] << ' ';
    }
    cout << endl;
}

void Sqlist::Inserlist(int Pos, int E)
{
    if (Pos < 1 || Pos > Length + 1)
    {
        return;
    }
    if (Length >= Listsize)
    {
        int* Elem1 = new int[Listsize + INCREMENT];
        for (int I = 0; I < Length; I++)
        {
            Elem1[I] = Elem[I];
        }
        delete[] Elem;
        Elem = Elem1;
        Listsize += INCREMENT;
    }

    int *P = &Elem[Pos - 1], *Q = &Elem[Length - 1];
    for (; P <= Q; Q--)
    {
        *(Q + 1) = *Q;
    }
    *P = E;
    Length++;
}

void Sqlist::Deletelist(int Pos, int& E)
{
    if (Pos < 1 || Pos > Length)
    {
        return;
    }
    int *P = &Elem[Pos - 1], *Q = &Elem[Length - 1];
    E = *P;
    for (; P < Q; P++)
    {
        *P = *(P + 1);
    }
    Length--;
}

int Sqlist::Search(int X)
{
    for (int I = 0; I < Length; I++)
    {
        if (X == Elem[I])
        {
            return I;
        }
    }
    return -1;
}

void Sqlist::Turnlist()
{
    int* Temp = new int;
    int *P = Elem, *Q = &Elem[Length - 1];
    for (; P < Q; P++, Q--)
    {
        *Temp = *P;
        *P = *Q;
        *Q = *Temp;
    }
}

void Mergelilst(Sqlist La, Sqlist Lb, Sqlist& Lc)
{
    int *Pa = La.Elem, *PaLast = &La.Elem[La.Length - 1];
    int *Pb = Lb.Elem, *PbLast = &Lb.Elem[Lb.Length - 1];

    Lc.Elem = new int[La.Length + Lb.Length];
    int* Pc = Lc.Elem;
    while (Pa <= PaLast && Pb <= PbLast)
    {
        if (*Pa <= *Pb)
        {
            *Pc = *Pa++;
        }
        else
        {
            *Pc++ = *Pb++;
        }
    }

    while (Pb <= PbLast)
    {
        *Pc++ = *Pb++;
    }
    while (Pa <= PaLast)
    {
        *Pc++ = *Pa++;
    }
    Lc.Length = La.Length + Lb.Length;
}

int main()
{
    Sqlist La;
    La.Initlistn(10);
    La.Print();
    La.Inserlist(8, 100);
    La.Print();
    int E;
    La.Deletelist(6, E);
    La.Print();
    La.Turnlist();
    La.Print();
    return 0;
}
