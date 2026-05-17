#include <iostream>
#include <string>
#include <bitset>

using namespace std;

string sessionText = "";
string sessionADN = "";

char bitiInNucleotida(bool b1, bool b2)
{
    if (!b1 && !b2) return 'A';
    if (!b1 && b2) return 'C';
    if (b1 && !b2) return 'G';
    return 'T';
}

int nucleotidaInBiti(char c)
{
    if (c == 'A') return 0;
    if (c == 'C') return 1;
    if (c == 'G') return 2;
    return 3;
}

bool esteADN(const string& s)
{
    if (s.empty()) return false;
    for (char c : s)
        if (c != 'A' && c != 'C' && c != 'G' && c != 'T')
            return false;
    return true;
}

string codareADN(const string& text, bool verbose)
{
    string adn = "";
    for (char c : text)
    {
        bitset<8> bits(c);
        string nuc = "";
        for (int i = 6; i >= 0; i -= 2)
            nuc += bitiInNucleotida(bits[i + 1], bits[i]);
        adn += nuc;
        if (verbose)
            cout << "  '" << c << "' -> " << bits << " -> " << nuc << "\n";
    }
    return adn;
}

string decodareADN(const string& adn, bool verbose)
{
    string text = "";
    for (size_t i = 0; i + 3 < adn.length() + 1; i += 4)
    {
        int ascii = 0;
        for (int j = 0; j < 4; ++j)
            ascii |= (nucleotidaInBiti(adn[i + j]) << (6 - j * 2));
        char c = static_cast<char>(ascii);
        text += c;
        if (verbose)
            cout << "  " << adn.substr(i, 4) << " -> " << bitset<8>(ascii) << " -> '" << c << "'\n";
    }
    return text;
}

int main()
{
    string opt;
    while (true)
    {
        cout << "\n=== SIMULATOR DE STOCARE MOLECULARA ===\n";
        cout << "1. Codare text -> ADN\n";
        cout << "2. Decodare ADN -> text\n";
        cout << "3. Cautare in secventa ADN\n";
        cout << "4. Complement ADN\n";
        cout << "5. Statistici secventa ADN\n";
        cout << "6. Vizualizare date sesiune\n";
        cout << "7. Despre aplicatie\n";
        cout << "0. Iesire\n";
        cout << "Optiunea: ";
        getline(cin, opt);

        if (opt == "1")
        {
            string text;
            cout << "Introduceti textul: ";
            getline(cin, text);
            if (text.empty()) { cout << "Text gol!\n"; continue; }

            cout << "Afisare pas cu pas? (da/nu): ";
            string r; getline(cin, r);
            bool verbose = (r == "da");

            string adn = codareADN(text, verbose);
            sessionText = text;
            sessionADN = adn;

            cout << "\nSecventa ADN: " << adn << "\n";
            cout << "Lungime text: " << text.length() << " caractere\n";
            cout << "Nucleotide:   " << adn.length() << "\n";
        }
        else if (opt == "2")
        {
            string adn;
            cout << "Introduceti secventa ADN: ";
            getline(cin, adn);
            if (!esteADN(adn)) { cout << "Secventa invalida!\n"; continue; }
            if (adn.length() % 4 != 0)
                cout << "Atentie: lungimea nu e multiplu de 4, ultimele nucleotide ignorate.\n";

            cout << "Afisare pas cu pas? (da/nu): ";
            string r; getline(cin, r);
            bool verbose = (r == "da");

            string text = decodareADN(adn, verbose);
            sessionText = text;
            sessionADN = adn;

            cout << "\nText decodat: " << text << "\n";
            cout << "Nucleotide:   " << adn.length() << "\n";
            cout << "Caractere:    " << text.length() << "\n";
        }
        else if (opt == "3")
        {
            string adnPrincipal;
            if (!sessionADN.empty())
            {
                cout << "Secventa din sesiune: " << sessionADN << "\n";
                cout << "Folosesti secventa din sesiune? (da/nu): ";
                string r; getline(cin, r);
                if (r == "da") adnPrincipal = sessionADN;
            }
            if (adnPrincipal.empty())
            {
                cout << "Introduceti catena ADN principala: ";
                getline(cin, adnPrincipal);
                if (!esteADN(adnPrincipal)) { cout << "ADN invalid!\n"; continue; }
            }

            string cuvant;
            cout << "Introduceti cuvantul de cautat: ";
            getline(cin, cuvant);
            string adnCautat = codareADN(cuvant, false);
            cout << "Secventa ADN cautata: " << adnCautat << "\n";

            int lenP = adnPrincipal.length();
            int lenC = adnCautat.length();
            bool gasit = false;

            for (int i = 0; i <= lenP - lenC; i++)
            {
                bool ok = true;
                for (int j = 0; j < lenC; j++)
                    if (adnPrincipal[i + j] != adnCautat[j]) { ok = false; break; }
                if (ok)
                {
                    cout << "Secventa gasita la pozitia " << i << "!\n";
                    gasit = true;
                }
            }
            if (!gasit) cout << "Secventa NU a fost gasita.\n";
        }
        else if (opt == "4")
        {
            string adn;
            if (!sessionADN.empty())
            {
                cout << "Secventa din sesiune: " << sessionADN << "\n";
                cout << "Folosesti secventa din sesiune? (da/nu): ";
                string r; getline(cin, r);
                if (r == "da") adn = sessionADN;
            }
            if (adn.empty())
            {
                cout << "Introduceti secventa ADN: ";
                getline(cin, adn);
                if (!esteADN(adn)) { cout << "ADN invalid!\n"; continue; }
            }

            string comp = "";
            for (char c : adn)
            {
                if (c == 'A') comp += 'T';
                else if (c == 'T') comp += 'A';
                else if (c == 'C') comp += 'G';
                else if (c == 'G') comp += 'C';
            }
            cout << "Original  : " << adn << "\n";
            cout << "Complement: " << comp << "\n";
        }
        else if (opt == "5")
        {
            string adn;
            if (!sessionADN.empty())
            {
                cout << "Secventa din sesiune: " << sessionADN << "\n";
                cout << "Folosesti secventa din sesiune? (da/nu): ";
                string r; getline(cin, r);
                if (r == "da") adn = sessionADN;
            }
            if (adn.empty())
            {
                cout << "Introduceti secventa ADN: ";
                getline(cin, adn);
                if (!esteADN(adn)) { cout << "ADN invalid!\n"; continue; }
            }

            int cntA = 0, cntC = 0, cntG = 0, cntT = 0;
            for (char c : adn)
            {
                if (c == 'A') cntA++;
                else if (c == 'C') cntC++;
                else if (c == 'G') cntG++;
                else if (c == 'T') cntT++;
            }
            int total = adn.length();
            cout << "\nNucleotida  | Nr. | Procent\n";
            cout << "------------|-----|--------\n";
            cout << "A (Adenina) | " << cntA << "   | " << (total ? cntA * 100 / total : 0) << "%\n";
            cout << "C (Citozina)| " << cntC << "   | " << (total ? cntC * 100 / total : 0) << "%\n";
            cout << "G (Guanina) | " << cntG << "   | " << (total ? cntG * 100 / total : 0) << "%\n";
            cout << "T (Timina)  | " << cntT << "   | " << (total ? cntT * 100 / total : 0) << "%\n";
            cout << "Total       | " << total << "\n";
            cout << "Raport GC: " << (total ? (cntG + cntC) * 100 / total : 0) << "%";
            cout << " | Raport AT: " << (total ? (cntA + cntT) * 100 / total : 0) << "%\n";
        }
        else if (opt == "6")
        {
            if (!sessionText.empty() || !sessionADN.empty())
            {
                cout << "Text original: " << (sessionText.empty() ? "(gol)" : sessionText) << "\n";
                cout << "Secventa ADN:  " << (sessionADN.empty() ? "(gol)" : sessionADN) << "\n";
                cout << "Lungime text:  " << sessionText.length() << " caractere\n";
                cout << "Nucleotide:    " << sessionADN.length() << "\n";
            }
            else
                cout << "Nu exista date in sesiunea curenta.\n";
        }
        else if (opt == "7")
        {
            cout << "\nSimulator de Stocare Moleculara v2.0\n";
            cout << "Fiecare caracter (8 biti) -> 4 nucleotide\n";
            cout << "  00 -> A  |  01 -> C  |  10 -> G  |  11 -> T\n";
            cout << "Exemplu: 'A' (ASCII 65 = 01000001)\n";
            cout << "  01->C  00->A  00->A  01->C  =>  CAAC\n";
        }
        else if (opt == "0")
        {
            cout << "La revedere!\n";
            break;
        }
        else
            cout << "Optiune invalida!\n";
    }
    return 0;
}