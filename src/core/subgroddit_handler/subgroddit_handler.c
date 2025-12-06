#include "subgroddit_handler.h"


void CreateSubgrodditCommand(ListSubgroddit* LS, const char* name){
    if (name[0] == '\0' || name[1] == '\0'){
        printf("Nama subgroddit minimal harus mengandung 'r/'!\n");
        return;
    }

    if (name[0] != 'r' || name[1] != '/'){
        printf("Nama subgroddit harus diawali 'r/'!\n");
        return;
    }

    if (IsSubgrodditExist(name, *LS)){
        printf("Subgroddit %s sudah ada!\nGunakan nama lain untuk Subgroddit baru.\n", name);
        return;
    }

    char subgrodditID[MAX_SUBGRODDIT_ID] = GenerateNextSubgrodditID(*LS);
    CreateSubgroddit(subgrodditID, name);
    printf("Subgroddit r/algorithms berhasil dibuat!\n");
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
}


void ViewSubgrodditCommand(ListSubgroddit LS, const char* name, const char* mode, const char* order){
    Subgroddit* sg = SearchSubgrodditName(name, LS);
    char arrowDisplay;
    if (sg == NULL){
        printf("Subgroddit %s belum ditemukan!\nGunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n", name);
        return;
    }

    ListPost posts = sg->posts;
    if (isStrEqual(order, "INCR")){
        arrowDisplay = '↑';
        if (isStrEqual(mode, "HOT")){

        }
        else if (isStrEqual(mode, "NEW")){

        }
        else{
            printf("Mode %s tidak dikenali!\nGunakan HOT atau NEW sebagai mode yang valid.\n", mode);
            return;
        }
    }
    else if (isStrEqual(order, "DECR")){
        arrowDisplay = '↓';
        if (isStrEqual(mode, "HOT")){

        }
        else if (isStrEqual(mode, "NEW")){

        }
        else{
            printf("Mode %s tidak dikenali!\nGunakan HOT atau NEW sebagai mode yang valid.\n", mode);
            return;
        }
    }
    else{
        printf("Order %s tidak dikenali!\nGunakan INCR atau DECR sebagai order yang valid.\n", order);
        return;
    }
    printf("═════════════════════════════════════════\n");
    printf("🔥  Subgroddit: %s (sorted by %s %c)\n", name, mode, arrowDisplay);
    printf("═════════════════════════════════════════\n");


    ListPost sortedPosts = SortListPost(posts, mode, order);
    for (int i = 1; i <= sortedPosts.length; i++){
        Post post = sortedPosts.front->info;
        char authorName[MAX_USERNAME_LEN] = "dummy"; //pakai fungsi search name by id untuk dapetin name author
        printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", i, post.post_id, post.title, post.upvotes, post.downvotes, authorName);
    }

    printf("═════════════════════════════════════════\n\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
}

void HandleCreateSubgrodditCommand(ListSubgroddit* LS){
    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan nama subgroddit. Contoh: CREATE_SUBGRODDIT r/algorithms\n");
        return;
    }
    char *subgrodditName = WordToString(currentWord);

    CreateSubgrodditCommand(LS, subgrodditName);
}

void HandleViewSubgrodditCommand(ListSubgroddit* LS){
    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan nama subgroddit. Contoh: VIEW_SUBGRODDIT r/algorithms HOT DECR\n");
        return;
    }
    char *name = WordToString(currentWord);

    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan mode pengurutan. Contoh: VIEW_SUBGRODDIT r/algorithms HOT DECR\n");
        return;
    }
    char *mode = WordToString(currentWord);

    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan order pengurutan. Contoh: VIEW_SUBGRODDIT r/algorithms HOT DECR\n");
        return;
    }
    char *order = WordToString(currentWord);

    ViewSubgrodditCommand(*LS, name, mode, order);
}


//Fungsi Helper

Subgroddit* SearchSubgrodditName(const char* name, ListSubgroddit LS){
    NodeSubgroddit* p = LS.front;
    while (p != NULL){
        if (isStrEqual(p->info.name, name)){
            return &p->info;
        }
        p = p->next;
    }
    return NULL;
}

char* GenerateNextSubgrodditID(ListSubgroddit LS){
    int idNum = ListUserLength(LS) + 1;
    char newID[MAX_SUBGRODDIT_ID];
    sprintf(newID, "%d", idNum);
    return newID;
}


ListPost SortListPost(ListPost posts, const char* mode, const char* order){
    return posts;
}


boolean IsSubgrodditExist(const char* name, ListSubgroddit LS){
    return (SearchSubgrodditName(name, LS) != NULL);
}