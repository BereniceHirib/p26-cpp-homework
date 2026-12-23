#include <iostream>
#include <cstring> // vr: unifier les strings... (cstring la lib c pour avoir strcmp)
#include <string>  //                             string la lib c++ pour le message d'erreur...
#include <stdexcept>

struct Couple
{
    const char *key;
    const int value;
    Couple *next;

    // Couple(char*c,int n): key(c), value(n), Couple(nullptr){}
    Couple(const char *c, const int n, Couple *ne = nullptr) : key(c), value(n), next(ne) {} // vr: je rajoute un constructeur avec la valeur de next

    // vr: je la mettrais plutôt dans la class Dict
    static int hash(const char *word)
    {
        int i = 0;
        char c = word[i];
        int S = 0;
        while (c != '\0')
        {
            S += 'c';
            i += 1;
            c = word[i];
        }
        return S;
    }
}; // vr: ; obligatoire

struct Dict
{
    int size;
    Couple **tab;

    // Dict(int n):size(n), tab(new Couple[size]){} // vr: tu veux un tableau de pointeurs sur pointeurs de Couple
    Dict(int n = 2027) : size(n), tab(new Couple *[size] {})
    {
        // vr: il faut que toutes les cases du tableau soient à nullptr donc tab(new Couple *[size]{}
        //     le {} est la liste d'initialisation, elle et mise à vide : donc c++ met tout au zéro du type ici nullptr
    } // vr: je mets une valeur par défaut pour la taille
    ~Dict(){
        delete []tab;
    }
    // vr: je te laisse faire le destructeur !!!

    void add(const char *word, const int n)
    {
        // int S = hash(word);
        int S = Couple::hash(word);
        // Couple new =Couple(word,n); // vr: tu ne peux pas donner le nom d'un opérateur (ici new) à une variable
        //     c'est un mot clé réservé
        // vr: tu ne l'ajoutes que si il n'y est pas déjà
        // Couple *new_cpl = new Couple(word, n);
        // Couple old = tab[S]; // vr: c'est une adresse pas un objet
        Couple *old = tab[S];
        // vr: 2 cas (1) il n'y a aucun élément dans cette liste
        //              ou tous les éléments ont une clé différente => on l'ajoute
        //           (2) la clé est déjà prise : on lance une exception
        while (old != nullptr)
        {
            // vr: on teste si la clé n'est pas déjà utilisée
            if (strcmp(old->key, word) == 0)
            {
                // vr: la clé est déjà utilisée pour un élément on refuse d'en mettre un nouveau
                throw std::runtime_error(std::string(word) + " : already in the Dict"); // vr: je fais le + des std::string
                // vr: j'ai mis runtime_error comme non d'exception : en trouver un meilleur !!!
            }
            old = old->next;
        }
        // vr: on se retouve là dans le cas (1)
        tab[S] = new Couple(word, n, tab[S]); // vr: si une liste d'élément existe dans tab[S]
                                              //     alors on met tab[S] comme next de l'élément juste créé dans tab[S]
    }

    // vr: faire une méthode is_in qui retourne true si la clé est dans le dict sinon false
    int search(const char *word)
    {
        // int S = hash(word); // vr: hash est définie dans Couple::
        int S = Couple::hash(word);
        if (tab[S] != nullptr)
        {
            // Couple C = tab[S]; // vr: c'est un pointeur pas un objet
            Couple *C = tab[S];
            while (C->next != nullptr)
            {
                // if (C->key==word
                if (strcmp(C->key, word) == 0)
                { // vr: attention c'est un tableau de char
                  // il faut appeler une fonction dédiée strcmp (rend 0 si les 2 strings sont égales)
                  // sinon tu fais l'égalité de deux pointeurs !!
                    return C->value;
                }
                C = C->next;
            }
            if (strcmp(C->key, word) == 0) // vr: les deux clés sont égales
                                           // vr: quoi que j'ai pu dire, il faut vérifier que les clés sont les mêmes !!!
                return C->value;
            // vr: on est là si aucune cĺé n'est égale, on lancera donc l'erreur
        }
        // std::cerr << "le mot n'est pas dans le dictionnaire" << std::endl; // vr: on déclenche une exception
        // si elle n'est pas rattrapée le prog s'arrête en abort
        throw std::runtime_error(std::string(word) + " : not in Dict");
    }

    bool is_in(const char *word)
    {
        // int S = hash(word); // vr: hash est définie dans Couple::
        int S = Couple::hash(word);
        if (tab[S] != nullptr)
        {
            // Couple C = tab[S]; // vr: c'est un pointeur pas un objet
            Couple *C = tab[S];
            while (C->next != nullptr)
            {
                // if (C->key==word
                if (strcmp(C->key, word) == 0)
                { // vr: attention c'est un tableau de char
                  // il faut appeler une fonction dédiée strcmp (rend 0 si les 2 strings sont égales)
                  // sinon tu fais l'égalité de deux pointeurs !!
                    return true;
                }
                C = C->next;
            }
            if (strcmp(C->key, word) == 0) // vr: les deux clés sont égales
                                           // vr: quoi que j'ai pu dire, il faut vérifier que les clés sont les mêmes !!!
                return true;
            // vr: on est là si aucune cĺé n'est égale, on lancera donc l'erreur
        }
        // std::cerr << "le mot n'est pas dans le dictionnaire" << std::endl; // vr: on déclenche une exception
        // si elle n'est pas rattrapée le prog s'arrête en abort
        return false;
    }

    // vr: pour debugger...
    void print()
    {
        for (int i = 0; i < size; i++)
        {
            Couple *current = tab[i];
            while (current)
            {
                std::cout << i << " (" << current->key << ", " << current->value << ")" << std::endl;
                current = current->next;
            }
        }
    }
}; // ; obligatoire

int main()
{
    try
    {
        Dict d;
        d.add("chat", 1);
        std::cout << d.search("chat") << std::endl;
        d.add("chien", 2);
        std::cout << d.search("chien") << std::endl;
        d.add("cheval", 3);
        std::cout << d.search("cheval") << std::endl;
        d.add("valche", 4);
        d.add("lavech", 5);
        d.add("claveh", 6);
        std::cout << d.search("claveh") << std::endl;
        d.print();
        std::cout << d.search("canard") << std::endl;
    }
    catch (const std::runtime_error &e)
    {
        std::cerr << e.what() << std::endl;
    }
    return 0;
}