#include <stdio.h>
#include <malloc.h>
#include <assert.h>
#include <string.h>
#include <stdbool.h>

#include "include/String.h"

typedef enum {
    asthir,
    utsav,
    aavedan
} aviprakar;

typedef struct avibyakti avibyakti;

typedef struct {
    size_t pehchaan; // 0 mukt asthir ko darshata hai
    const char* naam;
} asthirikar;

typedef struct {
    asthirikar tark;
    avibyakti* sarir;
} anusthan;

struct avibyakti {
    aviprakar prakar;
    union {
        asthirikar naam;
        anusthan kaam;
        struct {
            avibyakti* baya;
            avibyakti* daya;
        } arji;
    } jaisa_ki;
};

asthirikar simit_asthiriy(const char* naam, size_t pehchaan){
    return (asthirikar){
        .naam = naam,
        .pehchaan = pehchaan
    };
}

asthirikar mukt_asthiriy(const char* naam){
    return simit_asthiriy(naam, 0);
}

void baandho1(avibyakti* sarir, asthirikar tark){
    switch (sarir->prakar) {
        case asthir:
            if(strcmp(sarir->jaisa_ki.naam.naam, tark.naam) == 0){
                sarir->jaisa_ki.naam.pehchaan = tark.pehchaan;
            }
            break;
        case utsav:
            baandho1(sarir->jaisa_ki.kaam.sarir, tark);
            break;
        case aavedan:
            baandho1(sarir->jaisa_ki.arji.baya, tark);
            baandho1(sarir->jaisa_ki.arji.daya, tark);
            break;
        default:
            fprintf(stderr, "Vai kidhar aa gye??\n");
            break;
    }
}

avibyakti* baandho(avibyakti* avb){
    static size_t pehchaaniy = 1;
    switch (avb->prakar) {
        case asthir:
            return avb;
        case utsav:
            assert(avb->jaisa_ki.kaam.tark.pehchaan == 0);
            avb->jaisa_ki.kaam.tark.pehchaan = pehchaaniy++;
            baandho1(avb->jaisa_ki.kaam.sarir, avb->jaisa_ki.kaam.tark);
            baandho(avb->jaisa_ki.kaam.sarir);
            return avb;
        case aavedan:
            baandho(avb->jaisa_ki.arji.baya);
            baandho(avb->jaisa_ki.arji.daya);
            return avb;
        default:
            fprintf(stderr, "Vai kidhar aa gye??\n");
            break;
    }
}

avibyakti* asthiriy(const char* naam){
    avibyakti* avb = malloc(sizeof(avibyakti));
    assert(avb != NULL);
    avb->prakar = asthir;
    avb->jaisa_ki.naam = mukt_asthiriy(naam);
    return avb;
}

avibyakti* simit_utsaviy(asthirikar tark, avibyakti* sarir){
    avibyakti* avb = malloc(sizeof(avibyakti));
    assert(avb != NULL);
    avb->prakar = utsav;
    avb->jaisa_ki.kaam.tark = tark;
    avb->jaisa_ki.kaam.sarir = sarir;

    return avb;
}

avibyakti* utsaviy(const char* tark_naam, avibyakti* sarir){
    avibyakti* avb = malloc(sizeof(avibyakti));
    assert(avb != NULL);
    avb->prakar = utsav;
    avb->jaisa_ki.kaam.tark = mukt_asthiriy(tark_naam);
    avb->jaisa_ki.kaam.sarir = sarir;

    return avb;
}

avibyakti* aavediniy(avibyakti* baya, avibyakti* daya){
    avibyakti* avb = malloc(sizeof(avibyakti));
    assert(avb != NULL);
    avb->prakar = aavedan;
    avb->jaisa_ki.arji.baya = baya;
    avb->jaisa_ki.arji.daya = daya;
    return avb;
}

avibyakti* pratisthapna(asthirikar tark, avibyakti* sarir, avibyakti* daya){
    switch(sarir->prakar){
        case asthir:
            if((strcmp(sarir->jaisa_ki.naam.naam, tark.naam) == 0) && (sarir->jaisa_ki.naam.pehchaan == tark.pehchaan)){
                return daya;
            } else {
                return sarir;
            }
        case utsav:
            return simit_utsaviy(sarir->jaisa_ki.kaam.tark, pratisthapna(
                    tark, sarir->jaisa_ki.kaam.sarir, daya
                    ));
        case aavedan:
            return aavediniy(
                    pratisthapna(tark, sarir->jaisa_ki.arji.baya, daya),
                    pratisthapna(tark, sarir->jaisa_ki.arji.daya, daya)
                    );
        default:
            fprintf(stderr, "Vai kidhar aa gye??\n");
            break;
    }
}

avibyakti* ghatao(anusthan kaam, avibyakti* daya){
    return pratisthapna(kaam.tark, kaam.sarir, daya);
}

avibyakti* mulyankan(avibyakti* avb){
    switch (avb->prakar) {
        case asthir:
        case utsav:
            return avb;
        case aavedan:
            avibyakti* bb = mulyankan(avb->jaisa_ki.arji.baya);
            if(bb != avb->jaisa_ki.arji.baya){
                return aavediniy(bb, avb->jaisa_ki.arji.daya);
            }
            if(bb->prakar == utsav){
                return ghatao(bb->jaisa_ki.kaam, avb->jaisa_ki.arji.daya);
            } else {
                avibyakti* cc = mulyankan(avb->jaisa_ki.arji.daya);
                if(cc != avb->jaisa_ki.arji.daya){
                    return aavediniy(bb, cc);
                } else {
                    return avb;
                }
            }
        default:
            fprintf(stderr, "Vai kidhar aa gye??\n");
            break;
    }
}

void chaapo(avibyakti* avb){
    switch (avb->prakar) {
        case asthir:
            printf("%s", avb->jaisa_ki.naam.naam);
//            if(avb->jaisa_ki.naam.pehchaan > 0){
//                printf("#%zu", avb->jaisa_ki.naam.pehchaan);
//            }
            break;
        case utsav:
            printf("(");
//            printf("\\%s#%zu.", avb->jaisa_ki.kaam.tark.naam, avb->jaisa_ki.kaam.tark.pehchaan);
            printf("\\%s.", avb->jaisa_ki.kaam.tark.naam);
            chaapo(avb->jaisa_ki.kaam.sarir);
            printf(")");
            break;
        case aavedan:
            printf("(");
            chaapo(avb->jaisa_ki.arji.baya);
            printf(" ");
            chaapo(avb->jaisa_ki.arji.daya);
            printf(")");
            break;
        default:
            fprintf(stderr, "Vai kidhar aa gye??\n");
            break;
    }
}

void purn_chaapo(avibyakti* avb){
    chaapo(avb);
    printf("\n");
}

void purn_mulyankan(avibyakti* avb){
    purn_chaapo(avb);
    avibyakti* pehla = mulyankan(avb);
    while(pehla != avb){
        avb = pehla;
        purn_chaapo(avb);
        pehla = mulyankan(avb);
    }
}

typedef enum {
    nishan_amany,
    nishan_kosthak_suru,
    nishan_kosthak_band,
    nishan_lambu,
    nishan_bindu,
    nishan_chinh,
    nishan_ant
} nishan_prakar;

typedef struct {
    size_t suchak, rekharmv, rekha;
} sthitigya;

typedef struct {
    const char* samagri;
    String naam;
    size_t sankhya;
    sthitigya sthiti;
    nishan_prakar prakar;
} koshakar;

char bartaman_koshaxar(koshakar* k){
    if(k->sthiti.suchak >= k->sankhya) return 0;
    return k->samagri[k->sthiti.suchak];
}

char agla_koshaxar(koshakar* k){
    if(k->sthiti.suchak >= k->sankhya) return 0;
    char x = k->samagri[k->sthiti.suchak++];
    if(x == '\n'){
        k->sthiti.rekha += 1;
        k->sthiti.rekharmv = k->sthiti.suchak;
    }
    return x;
}

bool agla_kosh(koshakar* k){
    while(bartaman_koshaxar(k) == ' '){
        agla_koshaxar(k);
    }
    char x = agla_koshaxar(k);
    if(x == '\0'){
        k->prakar = nishan_ant;
        return false;
    }
    switch (x) {
        case '(': k->prakar = nishan_kosthak_suru; return true;
        case ')': k->prakar = nishan_kosthak_band; return true;
        case '\\': k->prakar = nishan_lambu; return true;
        case '.': k->prakar = nishan_bindu; return true;
    }
    if(is_alphanumeric_single(x)){
        k->prakar = nishan_chinh;
        k->naam = from_char(x);
        while (is_alphanumeric_single(bartaman_koshaxar(k))){
            x = agla_koshaxar(k);
            concat_char(&(k->naam), x);
        }
        return true;
    }
    k->prakar = nishan_amany;
    fprintf(stderr, "Vai kya daal rhe ho??\n");
    return false;
}

avibyakti* khandan(koshakar*);
bool apexit_kosh(koshakar* k, nishan_prakar prakar){
    if(!agla_kosh(k)) return false;
    if(k->prakar != prakar){
        fprintf(stderr, "Vai kya daal rhe ho??\n");
        return false;
    }
    return true;
}

avibyakti* khandan_utsav(koshakar* k){
    if(!apexit_kosh(k, nishan_chinh)) return NULL;
    const char* tark = strdup(k->naam->data);
    if(!apexit_kosh(k, nishan_bindu)) return NULL;
    avibyakti* sarir = khandan(k);
    if(sarir == NULL) return NULL;
    if(!apexit_kosh(k, nishan_kosthak_band)) return NULL;
    return utsaviy(tark, sarir);
}
avibyakti* khandan_aavedan(koshakar* k){
    avibyakti* baya = khandan(k);
    avibyakti* daya = khandan(k);
    if(!apexit_kosh(k, nishan_kosthak_band)) return NULL;
    return aavediniy(baya, daya);
}

avibyakti* khandan(koshakar* k){
    if(!agla_kosh(k)) return NULL;
    switch(k->prakar){
        case nishan_kosthak_suru:
            sthitigya abhi = k->sthiti;
            if(!agla_kosh(k)) return NULL;
            if(k->prakar == nishan_lambu){
                return khandan_utsav(k);
            } else {
                k->sthiti = abhi;
                return khandan_aavedan(k);
            }
        case nishan_chinh:
            return asthiriy(strdup(k->naam->data));
        default:
            fprintf(stderr, "Vai kya daal rhe ho??\n");
            return NULL;
    }
}

char jagah[1024];
typedef enum {
    NathiGananaGalti = -1,
    Sathik = 0,
    LekhaniGalti = 1,
    AndruniGalti = 2
} truti_sankhya_mela;

int pariganak(const char* filepath) {
    if(length_of_string(filepath) < 5){
        fprintf(stderr, "Natthi ka prarup <naam>.lam hota hai\n");
        return NathiGananaGalti;
    }
    FILE* f = fopen(filepath, "r");
    if(!f){
        fprintf(stderr, "Nathi `%s` parha nhi gya", filepath);
        return NathiGananaGalti;
    }
    char buffer[512] = {0};
    while(fscanf(f, "%511s", buffer) == 1){
        koshakar k = {
            .samagri = buffer,
            .sankhya = length_of_string(buffer)
        };
        avibyakti* avb = khandan(&k);
        if(!avb) continue;
        baandho(avb);
        purn_mulyankan(avb);
    };
    fclose(f);
    return Sathik;
}

void parasparik_niyantran(){
    for(;;){
        printf("lambu> ");
        fflush(stdout);
        if(!fgets(jagah, sizeof(jagah), stdin)) break;
        const char* sutra = jagah;
        koshakar k = {
                .samagri = sutra,
                .sankhya = length_of_string(sutra)
        };
        avibyakti* avb = khandan(&k);
        if(!avb) continue;
        baandho(avb);
        purn_mulyankan(avb);
    }
}

avibyakti* nathibyakti(const char* nathi){
    if(length_of_string(nathi) < 5){
        fprintf(stderr, "Natthi ka prarup <naam>.lam hota hai\n");
        return NULL;
    }
    FILE* f = fopen(nathi, "r");
    if(!f){
        fprintf(stderr, "Nathi `%s` parha nhi gya", nathi);
        return NULL;
    }
    char buffer[512] = {0};
    avibyakti* avb;
    while(fscanf(f, "%511s", buffer) == 1){
        koshakar k = {
                .samagri = buffer,
                .sankhya = length_of_string(buffer)
        };
        avb = khandan(&k);
        if(!avb) continue;
        baandho(avb);
    };
    fclose(f);
    return avb;
}

int main(){
    const char* satyata = "..\\satya.lam";
    const char* mithyata = "..\\mithya.lam";
    purn_chaapo(nathibyakti(satyata));
    purn_chaapo(nathibyakti(mithyata));
    avibyakti* satya = mulyankan(nathibyakti(satyata));
    avibyakti* mithya = mulyankan(nathibyakti(mithyata));
    avibyakti* x = asthiriy("x");
    avibyakti* y = asthiriy("y");
    avibyakti* uttar = aavediniy( aavediniy(satya, x), y);
    purn_mulyankan(uttar);
    return 1;
}
