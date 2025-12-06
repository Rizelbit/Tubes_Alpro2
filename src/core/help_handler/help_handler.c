#include <stdio.h>
#include "help_handler.h"

void HandleHelpCommand(User *currentUser) {
    printf("\n==================== [ HELP MENU ] ====================\n");

    /* KONDISI 1: BELUM LOGIN */
    if (currentUser == NULL) {
        printf("Anda sedang dalam mode tamu (Guest). Silakan login.\n\n");
        
        printf("Perintah Dasar:\n");
        printf("  REGISTER            -> Mendaftarkan akun baru.\n");
        printf("  LOGIN               -> Masuk ke dalam aplikasi.\n");
        printf("  LOAD                -> Memuat data dari folder konfigurasi.\n");
        printf("  QUIT                -> Keluar dari program.\n");
    } 
    
    /* KONDISI 2: SUDAH LOGIN */
    else {
        printf("Halo, %s! Berikut perintah yang bisa Anda gunakan:\n\n", currentUser->username);

        printf("[AKUN & SESI]\n");
        printf("  LOGOUT                                          -> Keluar dari akun saat ini.\n");
        printf("  PROFILE <USERNAME>                              -> Melihat profil diri sendiri atau orang lain.\n");
        printf("  SAVE                                            -> Menyimpan perubahaan atau kondisi saat ini.\n");
        printf("  QUIT                                            -> Keluar dari program.\n\n");

        printf("[KOMUNITAS & POST]\n");
        printf("  CREATE_SUBGRODDIT <NAME>                        -> Membuat subgroddit baru.\n");
        printf("  VIEW_SUBGRODDIT <NAME> <MODE> <ORDER>           -> Melihat daftar subgroddit.\n");
        printf("  POST                                            -> Membuat postingan baru.\n");
        printf("  VIEW_POST <PID>                                 -> Melihat detail post dan komentar.\n");
        printf("  DELETE_POST <PID>                               -> Menghapus post milik Anda.\n\n");

        printf("[INTERAKSI & KOMENTAR]\n");
        printf("  COMMENT <PID> <CID>                             -> Menambah komentar/balasan (-1 untuk Top Level).\n");
        printf("  DELETE_COMMENT <PID> <CID>                      -> Menghapus komentar milik Anda.\n");
        printf("  UPVOTE_POST <PID>                               -> Memberikan upvote pada post.\n");
        printf("  DOWNVOTE_POST <PID>                             -> Memberikan downvote pada post.\n");
        printf("  UNDO_VOTE_POST <PID>                             -> Melakukan undovote pada post.\n");
        printf("  UPVOTE_COMMENT <PID> <CID>                      -> Memberikan upvote pada comment.\n");
        printf("  DOWNVOTE_COMMENT <PID> <CID>                    -> Memberikan downvote pada comment.\n");
        printf("  UNDO_VOTE_COMMENT <PID> <CID>                    -> Melakukan undovote pada comment.\n\n");
        
        
        printf("[SOSIAL]\n");
        printf("  FOLLOW <USERNAME>                               -> Mengikuti pengguna lain.\n");
        printf("  UNFOLLOW <USERNAME>                             -> Berhenti mengikuti pengguna.\n");
        printf("  FOLLOWERS <USERNAME>                            -> Melihat pengikut diri sendiri.\n");
        printf("  FOLLOWING <USERNAME>                            -> Melihat akun yang diikuti.\n");

    }

    printf("=======================================================\n");
}