// vr: c'est très bien ce que tu fais
//     fais /= et / sans demander à une IA
/*
EXERCICE : la classe Rational (nombres rationnels)

Écrire une class Rational qui représente un nombre rationnel.

Attention:
   Écrivez une class pas une struct.
   Les attributs seront mis private:
   Et les méthodes public: ou private: (suivant les cas).

1) La normalisation
-------------------

    Les règles de normalisation à respecter (après appel des constructeurs ou de toutes méthodes) sont :
        1) le signe est porté par le numérateur ;
        2) le dénominateur est toujours strictement > à 0 ;
        3) (optionnel) la fraction est irréductible (pgcd du numérateur et du dénominateur est 1 ou -1) ;
        4) le rationnel nul est représenté par le numérateur à 0 et le dénominateur à 1.

    Ainsi 6/-4, si la règle 3 est prise, est stocké comme -3/2 (numérateur -3 et dénominateur 2)
                sinon comme -6/4 (numérateur -6 et dénominateur à 4).
    0/5 est stocké comme 0/1.

    Vous devez implémenter une méthode qui normalize un Rational i.e. applique les 4 règles.

    Vous pouvez mettre la fonction gcd - greatest common divisor - comme une méthode statique publique de votre classe.
    Deans un premier temps mettez une fonction gcd qui renvoie 1 (ok c'est faux vous corrigerez !)

2) La construction
------------------

   Par défaut (d'arguments), le constructeur construit le Rational nul i.e. numérateur à 0, dénominateur à 1.

   Ainsi si on réfléchit avec un seul constructeur de Rational avec ses deux arguments ayant des valeurs par défauts,
      on dispose de 3 constructeurs:

    Rational r(1, 2);
    r.print();        // 1/2

    Rational t(3);
    t.print();        // 3/1

    Rational u;
    u.print();        // 0/1

3) (optionnel) déclenchez des exceptions
----------------------------------------

    Utilisez la librairie <stdexcept> (qu il faut inclure) pour déclencher les exceptions
    i.e. signaler à l'utilisateur ses mauvaises utilisations de notre code.

    Par exemple, déclenchez l'erreur std::invalid_argument quand le dénominateur est nul :
        throw std::invalid_argument("denominator is nul")
    Pour rattraper l'erreur voir le main ci-dessous.

3) La surcharge des opérateurs : la somme et (optionnel) la division
--------------------------------------------------------------------

    1) Implémentez +=

        En C++ on peut "surcharger" (i.e. ré-écrire pour nos types de données) les opérateurs (+=, /=...).
        Comme nous l'avons vu pour l'affectation avec operator=.

        Rational r(1, 2);
        Rational t(3, 4);
        r+=t;   // met dans r la somme de r et de t
                // c++ appelle r.operator+=(t);

        (rappelez vous que nous passons les arguments const et par reférence)
        Donc la class Rational va définir une méthode
        void operator+= (const Rational& p) {.../...}

        (pour les avancés :
            cette fonction peut renvoyer le Rational modifié
            puisque la valeur de l'expression r+=t est bien r !!
            donc vous implémentez Rational& operator+= (const Rational& p) { .../...})

    2) Implémenter +
       comme une fonction globale qui prend deux Rational.

        Rational operator+ (const Rational& r, const Rational& t) {
        // votre code ici
        }

        Et, comme la fonction est globale, pour qu'elle accède aux attributs privés de la class Rational,
            celle-ci doit déclarer cette fonction comme ???

        (pour les avancés :
            codez + en utilisant += ainsi votre code n'aura pas deux implémentation de +m !!)


4) L´affichage
--------------

Rational r (1, 3);
r.print();  // affiche 1/3

*/

#include <iostream>
#include <stdexcept>
#include <cstdlib>

class Rational
{
private:
    int num;
    int den;

public:
    static int gcd(int a, int b) {
        a=abs(a); // vr: très bien
        b=abs(b);
        while (b!=0){
            int r = a%b ;
            a=b;
            b=r;
            }
        return a; // vr: parfait
        }
     // à implémenter soit là soit en dehors de la class

    Rational(int n = 0, int d = 1)
    // vr: utilise l'initialisation des attributs des classes
    //     c'est exactement fait pour cela
       : num(n), den(d)
    {
        // num=n; // vr: plus besoin de ces deux affectations
        // den=d;
        normalize();
    } // à implémenter soit là soit en dehors de la class
    
private :
    void normalize(){ // vr: très bien
        if (den==0){
            throw std::invalid_argument("denominator is nul");
        }
        if (num==0){
            den=1;
            return; // vr: là tu peux arrêter la fonction
                    //     num et den sont proprement initialisés
        }
        if (den<0){
            num=-num;
            den=-den;
        }
        int g=gcd(den,num);
        num=num/g;
        den=den/g;
    
    }
public :
    void print() {
        std::cout << num;
        std::cout << "/";
        std::cout << den << std::endl;
    }
    void operator+= (const Rational& p) {
        num=(num*p.den)+(p.num*den);
        den=den*p.den;
        normalize();
    }
    void operator/= (const Rational &p){
        if (p.num==0){
            throw std::invalid_argument("le dénominateur est nul !");
        }
        num=(num*p.den);
        den=den*p.num;
        normalize();
    }
};

inline Rational operator+ (const Rational& r, const Rational& t) {
        Rational S=r; //  vr: parfait tu utilises le constructeur de copy
                      //      qui est celui de c++ (pas besoin de le re-coder celui de c++ est parfait)
        S+=t;  // vr: très bien l'utilisation du +=
        return S;
}

inline Rational operator/ (const Rational& r, const Rational& t) {
        Rational S=r; 
        S/=t; 
        return S;
}
// dans test-rational.cpp
#include <iostream>
#include <stdexcept>

int main()
{
    Rational r; // 0
    r.print();

    Rational q(6, 4); // 3/2
    q.print();

    Rational g = 7;   // 7
    Rational t(8);

    q += g;
    q.print();
    Rational s = q / t;
    s.print();

    // if (r == q) // si operator== est implémenté
    // {
    //  .../...
    // }

    try
    {
        Rational z(1, 0);
    }
    catch (const std::invalid_argument &e)
    {
        std::cout << "franchement !! " << e.what() << std::endl;
    }

    return 0;
}