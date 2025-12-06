#include "subgroddit_handler.h"
#include <stdio.h>
#include <stdlib.h>

/* ================= HELPER FUNCTIONS ================= */

Subgroddit* SearchSubgrodditName(char* name, ListSubgroddit LS){
    NodeSubgroddit* p = LS.front;
    while (p != NULL){
        if (isStrEqual(p->info.name, name)){
            return &p->info;
        }
        p = p->next;
    }
    return NULL;
}

/* PERBAIKAN: Menggunakan buffer output parameter.
   Format disesuaikan dengan spek (S001, S002, dst).
*/
void GenerateNextSubgrodditID(ListSubgroddit LS, char *buffer){
    int idNum = ListSubgrodditLength(LS) + 1;
    // Format S + 3 digit angka (S001)
    sprintf(buffer, "S%03d", idNum);
}

char* FindUsernameById(ListUser LU, char* targetid){
    NodeUser* p = LU.front;
    while (p != NULL){
        if (isStrEqual(p->info.user_id, targetid)){
            return p->info.username;
        }
        p = p->next;
    }
    return "Unknown User";
}

boolean IsSubgrodditExist(char* name, ListSubgroddit LS){
    return (SearchSubgrodditName(name, LS) != NULL);
}

/* ================= MAIN COMMANDS ================= */

void CreateSubgrodditCommand(ListSubgroddit* LS, char* name){
    // Validasi 1: Minimal panjang (r/a)
    if (name[0] == '\0' || name[1] == '\0' || name[2] == '\0'){
        printf("Nama subgroddit tidak valid! Minimal karakter setelah 'r/'.\n");
        return;
    }

    // Validasi 2: Prefix r/
    if (name[0] != 'r' || name[1] != '/'){
        printf("Nama subgroddit harus diawali 'r/'!\n");
        return;
    }

    // Validasi 3: Unik
    if (IsSubgrodditExist(name, *LS)){
        printf("Subgroddit %s sudah ada! Gunakan nama lain.\n", name);
        return;
    }

    // 1. Generate ID (Safe Way)
    char subgrodditID[MAX_SUBGRODDIT_ID];
    GenerateNextSubgrodditID(*LS, subgrodditID);

    // 2. Buat Object Subgroddit
    Subgroddit newSub = CreateSubgroddit(subgrodditID, name);
    
    // 3. PENTING: Inisialisasi ListPost di dalamnya agar siap dipakai
    newSub.posts = ListPostCreate();

    // 4. PENTING: Masukkan ke dalam List Utama (Insert Last)
    ListSubgrodditPushBack(LS, newSub);

    printf("Subgroddit %s berhasil dibuat dengan ID %s!\n", name, subgrodditID);
    printf("Kamu dapat mulai membuat post di dalamnya dengan perintah POST.\n");
}

void ViewSubgrodditCommand(ListSubgroddit LS, ListUser LU, char* name, char* mode, char* order){
    Subgroddit* sg = SearchSubgrodditName(name, LS);
    char arrowDisplay;

    if (sg == NULL){
        printf("Subgroddit %s belum ditemukan!\n", name);
        printf("Gunakan perintah CREATE_SUBGRODDIT untuk membuatnya terlebih dahulu.\n");
        return;
    }

    // Validasi Order
    boolean isIncr = false;
    if (isStrEqual(order, "INCR")){
        isIncr = true;
    }
    else if (isStrEqual(order, "DECR")){
        isIncr = false;
    }
    else{
        printf("Order %s tidak dikenali! Gunakan INCR atau DECR.\n", order);
        return;
    }

    // Validasi Mode
    if (!isStrEqual(mode, "HOT") && !isStrEqual(mode, "NEW")){
        printf("Mode %s tidak dikenali! Gunakan HOT atau NEW.\n", mode);
        return;
    }

    if (isIncr){
        printf("═════════════════════════════════════════\n");
        printf("Subgroddit: %s (sorted by %s ↑)\n", name, mode);
        printf("═════════════════════════════════════════\n");
    }
    else{
        printf("═════════════════════════════════════════\n");
        printf("Subgroddit: %s (sorted by %s ↓)\n", name, mode);
        printf("═════════════════════════════════════════\n");
    }

    ListPost posts = sg->posts;
    if (ListPostIsEmpty(posts)){
        printf("   (Belum ada postingan di sini)\n");
    } else {
        // Sorting
        ListPost sortedPosts = SortListPost(posts, mode, order);
        
        NodePost *curr = sortedPosts.front;
        int i = 1;
        while (curr != NULL) {
            Post post = curr->info;
            char* authorName = FindUsernameById(LU, post.author_id);
            
            // Format Print
            if (isStrEqual(mode, "HOT")){
                printf("%d. [%s] %s (%d↑ / %d↓) - oleh %s\n", 
                    i, post.post_id, post.title, post.upvotes, post.downvotes, authorName);          
            }
            else{
                char postTime[16];
                WaktuToString(post.created_at, postTime);
                printf("%d. [%s] %s (%s) - oleh %s\n", 
                    i, post.post_id, post.title, postTime, authorName);  
            }
            i++;
            curr = curr->next;

        }
    }

    printf("═════════════════════════════════════════\n\n");
    printf("Gunakan VIEW_POST <ID> untuk melihat detail postingan.\n");
}

/* ================= HANDLERS ================= */

void HandleCreateSubgrodditCommand(ListSubgroddit* LS, User *currUser){
    if (currUser == NULL) {
        printf("Peringatan: Silahkan Login terlebih dahulu\n");
        return;
    }

    ADVWORD();
    if (EndWord) {
        printf("Peringatan: Masukkan nama subgroddit. Contoh: CREATE_SUBGRODDIT r/algorithms\n");
        return;
    }
    char *subgrodditName = WordToString(currentWord);

    CreateSubgrodditCommand(LS, subgrodditName);
    free(subgrodditName); // Jangan lupa free hasil WordToString
}

void HandleViewSubgrodditCommand(ListSubgroddit* LS, ListUser* LU, User *currUser){
    if (currUser == NULL) {
        printf("Peringatan: Silahkan Login terlebih dahulu\n");
        return;
    }

    ADVWORD();
    if (EndWord) {
        printf("Gagal: Nama subgroddit belum dimasukkan.\n");
        return;
    }
    char *name = WordToString(currentWord);

    ADVWORD();
    if (EndWord) {
        printf("Gagal: Mode belum dimasukkan (HOT/NEW).\n");
        free(name);
        return;
    }
    char *mode = WordToString(currentWord);

    ADVWORD();
    if (EndWord) {
        printf("Gagal: Order belum dimasukkan (INCR/DECR).\n");
        free(name); free(mode);
        return;
    }
    char *order = WordToString(currentWord);

    ViewSubgrodditCommand(*LS, *LU, name, mode, order);

    free(name);
    free(mode);
    free(order);
}

/* ================= SORTING LOGIC ================= */

ListPost SortListPost(ListPost posts, char* mode, char* order){
    // Copy list agar data asli tidak teracak
    ListPost newPosts = ListPostCreate();
    NodePost* p = posts.front;
    
    while (p != NULL){
        ListPostPushBack(&newPosts, p->info);
        p = p->next;
    }

    if (ListPostIsEmpty(newPosts)) return newPosts;

    // Bubble Sort pada Linked List
    boolean swapped;
    NodePost* ptr;
    NodePost* lptr = NULL;

    boolean isIncr = isStrEqual(order, "INCR");
    boolean isHot = isStrEqual(mode, "HOT");

    do {
        swapped = false;
        ptr = newPosts.front;

        while (ptr->next != lptr) {
            boolean doSwap = false;

            if (isHot) { // Mode HOT (Berdasarkan Upvotes)
                if (isIncr) doSwap = (ptr->info.upvotes > ptr->next->info.upvotes);
                else        doSwap = (ptr->info.upvotes < ptr->next->info.upvotes);
            } 
            else { // Mode NEW (Berdasarkan Waktu)
                // CompareWaktu return 1 jika T1 > T2, -1 jika T1 < T2
                int cmp = CompareWaktu(ptr->info.created_at, ptr->next->info.created_at);
                if (isIncr) doSwap = (cmp == 1); // Ascending (Lama ke Baru)
                else        doSwap = (cmp == -1); // Descending (Baru ke Lama)
            }

            if (doSwap) {
                Post temp = ptr->info;
                ptr->info = ptr->next->info;
                ptr->next->info = temp;
                swapped = true;
            }
            ptr = ptr->next;
        }
        lptr = ptr;
    } while (swapped);

    return newPosts;
}