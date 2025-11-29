#include <stdio.h>
#include "main.h"
#include "core/load.h"
#include "adt/list_berkait/linked_list_user.h"
#include "adt/list_berkait/linked_list_subgroddit.h"
#include "adt/list_berkait/linked_list_post.h"

int main() {
    ListUser daftarUser = ListUserCreate();
    ListSubgroddit daftarSubgroddit = ListSubgrodditCreate();

    printf("================================================================\n");
    printf(" TEST LOADER CONFIGURATION \n");
    printf("================================================================\n");

    Load("test/sample-data-spek", &daftarUser, &daftarSubgroddit);

    printf("\n================================================================\n");
    printf(" VERIFIKASI DATA USER \n");
    printf("================================================================\n");
    
    printf("Jumlah User Terload: %d\n", ListUserLength(daftarUser));
    
    if (!ListUserIsEmpty(daftarUser)) {
        printf("Daftar Username: ");
        ListUserPrint(daftarUser);
        printf("\n");

        ElTypeUser firstUser = ListUserFront(daftarUser);
        printf("\n[Check Data User Pertama]\n");
        printf("ID       : %s\n", firstUser.user_id);
        printf("Username : %s\n", firstUser.username);
        printf("Karma    : %d\n", firstUser.karma);
    } else {
        printf("GAGAL: List User Kosong.\n");
    }

    printf("\n================================================================\n");
    printf(" VERIFIKASI DATA SUBGRODDIT & POST \n");
    printf("================================================================\n");

    printf("Jumlah Subgroddit Terload: %d\n", ListSubgrodditLength(daftarSubgroddit));

    if (!ListSubgrodditIsEmpty(daftarSubgroddit)) {
        NodeSubgroddit *currSub = daftarSubgroddit.front;
        
        while (currSub != NULL) {
            Subgroddit s = currSub->info;
            printf("\n-------------------------------------------------\n");
            printf("Subgroddit Name : %s (ID: %s)\n", s.name, s.subgroddit_id);
            
            printf("Jumlah Post     : %d\n", ListPostLength(s.posts));
            printf("Daftar Post     : ");
            ListPostPrint(s.posts); 
            printf("\n");

            if (!ListPostIsEmpty(s.posts)) {
                ElTypePost firstPost = ListPostFront(s.posts);
                printf("   > Detail Post Pertama [%s]: \"%s\" oleh %s\n", 
                       firstPost.post_id, firstPost.content, firstPost.author_id);
            }

            currSub = currSub->next;
        }
    } else {
        printf("GAGAL: List Subgroddit Kosong.\n");
    }

    printf("\n================================================================\n");
    printf(" TEST SELESAI \n");
    printf("================================================================\n");



    /*
    Masukkan printah
    */

    while(1) {
        printf(">> ");
        InputCommand();
    }

    return 0;
}