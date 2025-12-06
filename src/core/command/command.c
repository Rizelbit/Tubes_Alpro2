#include "command.h"
#include "utils/ascii_art.h"

/* --- Helper Function untuk Hashing --- */
static void BatchHashPasswords(ListUser *l) {
    NodeUser *curr = l->front;
    while (curr != NULL) {
        char oldPass[255]; 
        int i = 0;
        while (curr->info.password[i] != '\0' && i < 254) {
            oldPass[i] = curr->info.password[i];
            i++;
        }
        oldPass[i] = '\0';

        HashPassword(oldPass, curr->info.password);
        
        curr = curr->next;
    }
}

command_state FindState(Word command) {
    if (isWordStrEqual(command, "REGISTER")) return REGISTER;
    if (isWordStrEqual(command, "LOGIN")) return LOGIN;
    if (isWordStrEqual(command, "LOGOUT")) return LOGOUT;
    if (isWordStrEqual(command, "QUIT")) return QUIT;
    if (isWordStrEqual(command, "POST")) return POST;
    if (isWordStrEqual(command, "PROFILE")) return PROFILE;
    if (isWordStrEqual(command, "VIEW_POST")) return VIEW_POST;
    if (isWordStrEqual(command, "DELETE_POST")) return DELETE_POST;
    if (isWordStrEqual(command, "CREATE_SUBGRODDIT")) return CREATE_SUBGRODDIT;
    if (isWordStrEqual(command, "VIEW_SUBGRODDIT")) return VIEW_SUBGRODDIT;
    if (isWordStrEqual(command, "COMMENT")) return COMMENT;
    if (isWordStrEqual(command, "DELETE_COMMENT")) return DELETE_COMMENT;
    if (isWordStrEqual(command, "UPVOTE_POST")) return UPVOTE_POST;
    if (isWordStrEqual(command, "DOWNVOTE_POST")) return DOWNVOTE_POST;
    if (isWordStrEqual(command, "UNDO_VOTE_POST")) return UNDOVOTE_POST;
    if (isWordStrEqual(command, "UPVOTE_COMMENT")) return UPVOTE_COMMENT;
    if (isWordStrEqual(command, "DOWNVOTE_COMMENT")) return DOWNVOTE_COMMENT;
    if (isWordStrEqual(command, "UNDO_VOTE_COMMENT")) return UNDOVOTE_COMMENT;
    if (isWordStrEqual(command, "FOLLOW")) return FOLLOW;
    if (isWordStrEqual(command, "UNFOLLOW")) return UNFOLLOW;
    if (isWordStrEqual(command, "FOLLOWERS")) return FOLLOWERS;
    if (isWordStrEqual(command, "FOLLOWING")) return FOLLOWING;
    if (isWordStrEqual(command, "SAVE")) return SAVE;
    if (isWordStrEqual(command, "LOAD")) return LOAD;
    if (isWordStrEqual(command, "HELP")) return HELP;
    if (isWordStrEqual(command, "ACTIVATE_HASHING")) return ACTIVATE_HASHING;
    if (isWordStrEqual(command, "ENCRYPT_DATA")) return ENCRYPT_DATA;
    
    return INVALID;
}

static User *GetUserPointerByIndex(ListUser *LU, int idx) {
    NodeUser *p = LU->front;
    int i = 0;
    while (p != NULL && i < idx) {
        p = p->next;
        i++;
    }
    if (p == NULL) return NULL;
    return &(p->info);
}

void InputCommand(ListSubgroddit *LS, ListManager *PM, ListKomentar *LK, ListVote *LV, User **currUser, ListUser *LU, SocialGraph *SG) {
    STARTWORD();
    if (EndWord) return;

    command_state now_command = FindState(currentWord);

    switch (now_command) {
        case VIEW_POST:
            printPosted();
            HandleViewPost(*LS, *PM, *LK);
            break;
        case COMMENT:
            printCommented();
            CommentCommand(LS, LK, PM, *currUser);
            break;
        case DELETE_COMMENT:
            DeleteCommentCommand(LS, LK, PM, LU, *currUser);
            break;
        case REGISTER:
            RegisterUser(LU);
            break;
        case LOGIN:
            Login(LU);
            if (IsUserLoggedIn()) {
                int idx = GetLoggedInUserIndex();
                *currUser = GetUserPointerByIndex(LU, idx);
            }
            break;
        case LOGOUT:
            Logout();
            *currUser = NULL;
            break;
        case POST:
            printPosted();
            HandlePost(LS, PM, *currUser);
            break;
        case DELETE_POST:
            HandleDeletePost(LS, PM, LK, LU, *currUser);
            break;
        case QUIT:
            printf("Bye bye!\n");
            exit(0);
            break;
        case PROFILE:
            HandleProfileCommand(LU, LS, LK, SG, *currUser);
            break;
        case SAVE:
            {
                printf("Masukkan nama folder penyimpanan: ");
                STARTWORD();
                char *folderName = WordToString(currentWord);
                Save(folderName, *LU, *LS, *LK, *SG, *LV);
                free(folderName);
            }
            break;

        case LOAD:
            {
                if (*currUser != NULL || IsUserLoggedIn()) {
                    printf("Anda harus keluar (LOGOUT) terlebih dahulu untuk melakukan LOAD.\n");
                } else {
                    printf("Masukkan nama folder yang hendak dimuat: ");
                    STARTWORD();
                    char *folderName = WordToString(currentWord);
                    Load(folderName, LU, LS, LK, PM, SG, LV);
                    free(folderName);
                }
            }
            break;
        case CREATE_SUBGRODDIT:
            printSubGroditt();
            HandleCreateSubgrodditCommand(LS, *currUser);
            break;
        case VIEW_SUBGRODDIT:
            printSubGroditt();
            HandleViewSubgrodditCommand(LS, LU, *currUser);
            break;
        case UPVOTE_POST:
            printVoted();
            HandleUpvotePost(LS, LV, LU, *currUser);
            break;
        case DOWNVOTE_POST:
            printVoted();
            HandleDownvotePost(LS, LV, LU, *currUser);
            break;
        case UNDOVOTE_POST:
            printVoted();
            HandleUndoVotePost(LS, LV, LU, *currUser);
            break;
        case UPVOTE_COMMENT:
            printVoted();
            HandleUpvoteComment(LS, LK, LV, LU, *currUser);
            break;
        case DOWNVOTE_COMMENT:
            printVoted();
            HandleDownvoteComment(LS, LK, LV, LU, *currUser);
            break;
        case UNDOVOTE_COMMENT:
            printVoted();
            HandleUndoVoteComment(LS, LK, LV, LU, *currUser);
            break;
        case FOLLOW:
            HandleFollowCommand(LU, SG);
            break;
        case UNFOLLOW:
            HandleUnfollowCommand(LU, SG);
            break;
        case FOLLOWERS:
            HandleFollowersCommand(LU, SG);
            break;
        case FOLLOWING:
            HandleFollowingCommand(LU, SG);
            break;
        case HELP:
            printHelp();
            HandleHelpCommand(*currUser);
            break;
        case ACTIVATE_HASHING:
            {
                if (isHashingActive) {
                    printf("Hashing password SUDAH AKTIF.\n");
                } else {
                    printf("\n[!!!] PERINGATAN KEAMANAN [!!!]\n");
                    printf("Anda akan mengaktifkan Hashing Password.\n");
                    printf("Seluruh password di memori akan dikonversi menjadi Hash.\n");
                    printf("Ketik 'Y' untuk konfirmasi: ");
                    
                    STARTWORD();
                    char *confirm = WordToString(currentWord);
                    
                    if (isStrEqual(confirm, "Y") || isStrEqual(confirm, "y")) {
                        BatchHashPasswords(LU);
                        ActivateHashing();
                        printf(">> SUCCESS: Hashing telah diaktifkan.\n");
                        printf(">> INFO: Lakukan SAVE untuk update file user.csv.\n");
                    } else {
                        printf("Aksi dibatalkan.\n");
                    }
                    free(confirm);
                }
            }
            break;

        case ENCRYPT_DATA:
            {
                ADVWORD();
                if (EndWord) {
                    printf("Gunakan perintah: ENCRYPT_DATA <ON/OFF>\n");
                } else {
                    char *arg = WordToString(currentWord);
                    if (isStrEqual(arg, "ON")) {
                        if (isEncryptionActive) {
                            printf("Enkripsi file sudah aktif.\n");
                        } else {
                            SetEncryption(true);
                            printf(">> Enkripsi file DIAKTIFKAN (efek saat SAVE).\n");
                        }
                    } else if (isStrEqual(arg, "OFF")) {
                        if (!isEncryptionActive) {
                            printf("Enkripsi file sudah non-aktif.\n");
                        } else {
                            SetEncryption(false);
                            printf(">> Enkripsi file DINONAKTIFKAN (efek saat SAVE).\n");
                        }
                    } else {
                        printf("Argumen tidak dikenali. Gunakan ON atau OFF.\n");
                    }
                    free(arg);
                }
            }
            break;
        case INVALID:
            {
                printf("Command tidak valid sama sekali!\n");
                break;
            }
    }

}
