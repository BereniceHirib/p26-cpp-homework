#include <iostream>

struct Couple{
    const char *key ;
    const int value ;
    Couple *next;

    Couple(char*c,int n): key(c), value(n), Couple(nullptr){} 

    static int hash(const char*word){
        int i=0;
        char c = word[i];
        int S = 0;
        while (c != '\0'){
            S+='c';
            i+=1;
            c=word[i];
        }
        return S;
    }
}

struct Dict{
    int size;
    Couple**tab;

    Dict(int n):size(n), tab(new Couple[size]){}

    void add(const char*word, const int n){
        int S = hash(word);
        Couple new =Couple(word,n);
        Couple old=tab[S];
        if (old!=nullptr){
            while(old!=nullptr){
                old=old.next;
            }
            old.next=C;
        }
        else{
            tab[S]=C;
        }
    }

    int search(const char* word){
        int S = hash(word);
        if (tab[S]!=nullptr){
            Couple C = tab[S];
            while (C.next!=nullptr){
                if (C.key==word){
                    return C.value;
                }
                C=C.next;
            }
            return C.value;
        }
        std::cerr<<"le mot n'est pas dans le dictionnaire"<<std::endl;
    }
}
