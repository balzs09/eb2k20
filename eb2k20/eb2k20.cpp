// eb2k20.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string.h>
#include <ctime>
#include <vector>


using namespace std;
int golszamvalaszto() {
    double val = (double)rand() / RAND_MAX;
    if (val < 0.02)
        return 5;
    else if (val < 0.06)
        return 4;
    else if (val < 0.16)
        return 3;
    else if (val < 0.36)
        return 0;
    else if (val < 0.60)
        return 2;
    else
        return 1;
}

struct Csapat {
    string nev;
    int pont;
    int golarany;
    int rugottgolok;
    int meccsgol;
    
};
void meccsgeneralo(Csapat& csapat1, Csapat& csapat2)
{
    Csapat gyoztes;
    int gol1 = golszamvalaszto();
    int gol2 = golszamvalaszto();
    csapat1.meccsgol = gol1;
    csapat2.meccsgol = gol2;
    csapat1.golarany = csapat1.golarany + gol1 - gol2;
    csapat2.golarany = csapat2.golarany + gol2 - gol1;
    csapat1.rugottgolok = csapat1.rugottgolok + gol1;
    csapat2.rugottgolok = csapat2.rugottgolok + gol2;


    if (gol1 > gol2)
    {
        cout << csapat1.nev << "-" << csapat2.nev << " " << gol1 << "-" << gol2 << endl;
        csapat1.pont = csapat1.pont + 3;
          
            

    }
    if (gol1 == gol2)
    {
        cout << csapat1.nev << "-" << csapat2.nev << " " << gol1 << "-" << gol2 << endl;
        csapat1.pont = csapat1.pont + 1;
        csapat2.pont = csapat2.pont + 1;
        
    }
    if (gol1 < gol2)
    {
        cout << csapat1.nev << "-" << csapat2.nev << " " << gol1 << "-" << gol2 << endl;
        csapat2.pont = csapat2.pont + 3;
         

    }
}
int hosszabitasgolok() 
{
    double val = (double)rand() / RAND_MAX;
    if (val < 0.02)
        return 3;
    else if (val < 0.08)
        return 2;
    else if (val < 0.36)
        return 1;
    else
        return 0;
}
int tizeneggyesek() 
{
    double val = (double)rand() / RAND_MAX;
    if (val < 0.25)
        return 0;
    else
        return 1;
}
Csapat KOmeccsgeneralo(Csapat& csapatX, Csapat& csapatY) 
{
    Csapat gyoztes;
    meccsgeneralo(csapatX, csapatY);
    if (csapatX.meccsgol > csapatY.meccsgol) gyoztes = csapatX;
    if (csapatX.meccsgol < csapatY.meccsgol) gyoztes = csapatY;

    if (csapatX.meccsgol == csapatY.meccsgol) 
    {
        
        int hosszabitasgol1 = hosszabitasgolok();
        int hosszabitasgol2 = hosszabitasgolok();
        int gol1 = csapatX.meccsgol + hosszabitasgol1;
        int gol2 = csapatY.meccsgol + hosszabitasgol2;
        cout << csapatX.nev << "-" << csapatY.nev << " " << gol1 << "-" << gol2 <<"(hosszabitas utan)"<<"  ";
        if (gol1 > gol2)   gyoztes = csapatX;
        if (gol1 < gol2)   gyoztes = csapatY;
        if (gol1 == gol2)
        {
            int jotizuk1 = 0;
            int jotizuk2 = 0;
            for (int i = 1; i < 6&& 5 - i > jotizuk1 - jotizuk2 && 5 - i > jotizuk2 - jotizuk1; i++)
            { 
                int tizu1 = tizeneggyesek();
                int tizu2 = tizeneggyesek();
                if (tizu1 == 1) jotizuk1++;
                if (tizu2 == 1) jotizuk2++;
            }
            while (jotizuk1 == jotizuk2)
            {
                int tizu1 = tizeneggyesek();
                int tizu2 = tizeneggyesek();
                if (tizu1 == 1) jotizuk1++;
                if (tizu2 == 1) jotizuk2++;
            }
            cout << "Tizenegyesek:" << jotizuk1 << "-" << jotizuk2 << endl;
            if (jotizuk1 > jotizuk2)   gyoztes = csapatX;
            if (jotizuk1 < jotizuk2)   gyoztes = csapatY;
        }
        else cout << endl;
    }
    return gyoztes;
    

}
std::vector<Csapat> KOparharcgeneralo(Csapat(Tomb1)[8], Csapat(Tomb2)[8])
{
    cout << "Nyolcaddontok:" << endl;
    cout << " " << endl;
    srand(time(NULL));
    int min = 1;
    int max = 8;

    std::vector<Csapat> gyoztesek;
    while (max > 0)
    {
        int  rand1 = rand() % max ;
        int rand2 = rand() % max ;
        Csapat KO1gyoztes = KOmeccsgeneralo(Tomb1[rand1], Tomb2[rand2]);
        gyoztesek.push_back(KO1gyoztes);
        for (int i = rand1 + 1; i < max;i++) 
        {
            Tomb1[i - 1] = Tomb1[i];
        }
        for (int j = rand2 + 1; j < max; j++)
        {
            Tomb2[j - 1] = Tomb2[j];
        }
        max = max - 1;
        
    }
    return gyoztesek;
}
std::vector<Csapat> Top8esTop4(std::vector<Csapat> csapatok) 
{   
    srand(time(NULL));
    std::vector<Csapat> gyoztesek;
    while (csapatok.size() > 0) 
    {
        int rand1 = rand() % csapatok.size();
        Csapat csapat1 = csapatok[rand1];
        csapatok.erase(csapatok.begin() + rand1 );
        int rand2 = rand() % csapatok.size();
        Csapat csapat2 = csapatok[rand2];
        csapatok.erase(csapatok.begin() + rand2 );
        Csapat KO2gyoztes = KOmeccsgeneralo(csapat1,csapat2);
        gyoztesek.push_back(KO2gyoztes);
    }
    return gyoztesek;
}
void csapatcsere(Csapat& csapat1,Csapat& csapat2)
{
      Csapat seged = csapat2;
      csapat2 = csapat1;
      csapat1 = seged;  

}

void csoportgeneralo(Csapat (&Csoportx)[4], std::string csoportNev)
{

    cout << csoportNev << ":" << endl;
    cout << "Eredmenyek:" << endl;
    for (int i = 0; i < 3; i++)
    {
        for (int j = i + 1; j < 4; j++)
        {
            meccsgeneralo(Csoportx[i], Csoportx[j]);
        }
    }

    cout << " " << endl;
    cout << "Tabella:" << endl;
   
    for (int i = 0; i < 3; i++)
    {
        for (int j = i + 1; j < 4; j++)
        {
            if (Csoportx[i].pont < Csoportx[j].pont)
            {
                csapatcsere (Csoportx[i],Csoportx[j]);
            }
            else
            {
                {
                    if (Csoportx[i].pont == Csoportx[j].pont  && Csoportx[i].golarany < Csoportx[j].golarany)
                    {
                        csapatcsere(Csoportx[i],Csoportx[j]);
                    }
                    else
                    {
                        if (Csoportx[i].pont == Csoportx[j].pont && Csoportx[i].golarany==Csoportx[j].golarany&& Csoportx[i].rugottgolok < Csoportx[j].rugottgolok)
                        {
                            csapatcsere(Csoportx[i], Csoportx[j]);
                        }
                    }
                }

            }
        }
    }
    for (int i = 0; i < 4; i++)
    {
        cout << Csoportx[i].nev << "-" << Csoportx[i].pont << " " << "GK=" << Csoportx[i].golarany << "  " << "RG=" << Csoportx[i].rugottgolok << endl;
    }
    cout << " " << endl;

}
void azonoshelyezesek(Csapat(&harmadikok)[6])
{
    for (int i = 0; i < 5; i++)
    {
        for (int j = i + 1; j < 6; j++)
        {
            if (harmadikok[i].pont < harmadikok[j].pont)
            {
                csapatcsere(harmadikok[i], harmadikok[j]);
            }
            else
            {
                {
                    if (harmadikok[i].pont == harmadikok[j].pont && harmadikok[i].golarany < harmadikok[j].golarany)
                    {
                        csapatcsere(harmadikok[i], harmadikok[j]);
                    }
                    else
                    {
                        if (harmadikok[i].pont == harmadikok[j].pont && harmadikok[i].golarany == harmadikok[j].golarany&& harmadikok[i].rugottgolok < harmadikok[j].rugottgolok)
                        {
                            csapatcsere(harmadikok[i], harmadikok[j]);
                        }
                    }
                }

            }
        }
    }
    for (int i = 0; i < 6; i++)
    {
        cout << harmadikok[i].nev << "-" << harmadikok[i].pont << " " << "GK=" << harmadikok[i].golarany << "  " << "RG=" << harmadikok[i].rugottgolok << endl;
    }
    cout << " " << endl;
}

int main()
{
    srand(time(NULL));

    Csapat csoportA[4]{ { "Olaszorszag", 0, 0  }, { "Torokorszag",0,0 }, { "Wales",0 ,0 }, { "Svajc",0 } };
    csoportgeneralo(csoportA, "A-csoport");
    Csapat csoportB[4]{ {"Belgium",0,0 }, { "Dania",0,0 }, { "Finnorszag",0,0 }, { "Oroszorszag",0,0 } };
    csoportgeneralo(csoportB, "B-csoport");
    Csapat csoportC[4]{ {"Hollandia",0,0 }, { "Ausztria",0,0 }, { "Ukrajna",0,0 }, { "Eszak-Macedonia",0,0 } };
    csoportgeneralo(csoportC, "C-csoport");
    Csapat csoportD[4]{ {"Horvatorszag",0,0 }, { "Csehorszag",0,0 }, { "Anglia",0,0 }, { "Skocia",0,0 } };
    csoportgeneralo(csoportD, "D-csoprt");
    Csapat csoportE[4]{ { "Spanyolorszag",0,0 }, { "Svedorszag",0,0 }, { "Lengyelorszag",0,0 }, { "Szlovakia",0,0 } };
    csoportgeneralo(csoportE, "E-csoport");
    Csapat csoportF[4]{ { "Magyarorszag", 0,0 }, { "Nemetorszag", 0,0 }, { "Franciaorszag" , 0,0 }, { "Portugalia" , 0,0 } };
    csoportgeneralo(csoportF, "F-csoport");
    cout << "Masodikok sorrendje:" << endl;
    Csapat Masodikok[6]{ csoportA[1],csoportB[1],csoportC[1],csoportD[1],csoportE[1],csoportF[1] };
    azonoshelyezesek(Masodikok);
    cout << "Harmadikok sorrendje:" << endl;
    Csapat Harmadikok[6]{ csoportA[2],csoportB[2],csoportC[2],csoportD[2],csoportE[2],csoportF[2] };
    azonoshelyezesek(Harmadikok);
    Csapat Kiemeltek[8]{ csoportA[0],csoportB[0],csoportC[0],csoportD[0],csoportE[0],csoportF[0],Masodikok[0],Masodikok[1] };
    Csapat NemKiemeltek[8]{ Masodikok[2],Masodikok[3],Masodikok[4],Masodikok[5],Harmadikok[0],Harmadikok[1],Harmadikok[2],Harmadikok[3] };
    std::vector<Csapat> top8 = KOparharcgeneralo(NemKiemeltek, Kiemeltek);
    cout << " " << endl;
    cout << "Negyeddontok:" << endl;
    cout << " " << endl;
    std::vector<Csapat> top4 = Top8esTop4(top8);
    cout << " " << endl;
    cout << "Elodonotok:" << endl;
    cout << " " << endl;
    std::vector<Csapat> dontosok = Top8esTop4(top4);
    cout << " " << endl;
    cout << "Donto:" << endl;
    cout << " " << endl;
    Csapat EBgyoztes = KOmeccsgeneralo(dontosok[0], dontosok[1]);
    cout << " " << endl;
    cout << "A 2020-as EB gyoztese:" << endl;
    cout << " ";
    cout << EBgyoztes.nev << endl;

   
  
    /*Meccs It_NE = { 0, ITA, NED ,0,0 };
    for (int i = 0;i < 5;i++)
    {
        meccsgeneralo(It_NE);
        cout << ITA.golarany << It_NE.gol1;
    }*/
    

}



// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
