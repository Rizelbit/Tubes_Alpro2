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


void CreateSubgrodditCommand(const char* name){
    if (name[0] == NULL || name[1] == NULL){
        printf("Nama subgroddit minimal harus mengandung 'r/'!\n");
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


void ViewSubgrodditCommand(const char* name, const char* mode, const char* order){
    ListSubgroddit list; //dummy
    Subgroddit* sg = SearchSubgrodditName(name, list);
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
    printf("🔥  Subgroddit: %s (sorted by %s %s)\n", name, mode, arrowDisplay);
    printf("═════════════════════════════════════════\n");


    ListPost sortedPosts = SortListPost(posts, mode, order);
    for (int i = 1; i <= sortedPosts.length; i++){
        Post post = sortedPosts.front->info;
        char authorName[MAX_USERNAME_LEN] = post.author_id; //pakai fungsi search name by id untuk dapetin name author
        printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", i, post.post_id, post.title, post.upvotes, post.downvotes, authorName);
    }

    printf("═════════════════════════════════════════\n\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
}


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