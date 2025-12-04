#include "subgrodit.h"

int currentSubgrodditID = 0;

Subgroddit CreateSubgroddit(const char* subgroddit_id, const char* name, ListPost posts){
    Subgroddit s;
    StrCpy(s.subgroddit_id, subgroddit_id, MAX_SUBGRODDIT_ID);
    StrCpy(s.name, name, MAX_SUBGRODDIT_NAME_LEN);
    s.posts = posts;
    //To do: Tambah subgroddit ke list subgroddit
    return s;
}

void CommandCreateSubgroddit(const char* name){
    if (name[0] == NULL || name[1] == NULL){
        printf("Nama subgroddit minimal harus mengandung 'r/'!");
        return;
    }

    if (name[0] != 'r' || name[1] != '/'){
        printf("Nama subgroddit harus diawali 'r/'!\n");
        return;
    }

    ListSubgroddit listSg; //dummy
    if (IsSubgrodditExist(name, listSg)){
        printf("Subgroddit %s sudah ada!\nGunakan nama lain untuk Subgroddit baru.\n", name);
        return;
    }

    ListPost posts;
    CreateSubgroddit(currentSubgrodditID, name, posts);
    printf("Subgroddit r/algorithms berhasil dibuat!\n");
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
}

void CommandViewSubgroddit(const char* name, const char* mode, const char* order);
/*Cari subgroddit dengan nama name*/
/*Jika ketemu cek mode dan sorting berdasarkan mode new atau hot*/
/*Cek apakah yang diinginkan asc atau dsc*/
/*Tampilkan post sesuai dengan judulnya*/

Subgroddit* SearchSubgrodditName(const char* name, ListSubgroddit list){
    NodeSubgroddit* p = list.front;
    while (p != NULL){
        if (isStrEqual(p->info.name, name)){
            return p->info;
        }
        p = p->next;
    }
    return NULL;
}

ListPost SortListPost(ListPost posts, const char* mode, const char* order);

boolean IsSubgrodditExist(const char* name, ListSubgroddit list){
    return (SearchSubgrodditName != NULL);
}