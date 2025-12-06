#ifndef POST_HANDLER_H
#define POST_HANDLER_H

#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/post_comment/post_comment_manager.h"
#include "../../adt/mesin_kata/mesinkata.h"
#include "../../adt/waktu/waktu.h"

/**
 * Menangani perintah POST.
 * I.S. Pengguna sudah login (currentUser != NULL).
 * F.S. Post baru terbentuk di Subgroddit yang valid dan CommentTree baru terdaftar di Manager.
 */
void HandlePost(ListSubgroddit *listSub, ListManager *listMgr, User *currentUser);

/**
 * Menangani perintah VIEW_POST [ID].
 * I.S. Input ID dibaca dari mesin kata.
 * F.S. Menampilkan detail post dan komentar jika ID valid.
 */
void HandleViewPost(ListSubgroddit listSub, ListManager listMgr, ListKomentar listKom);

/**
 * Menangani perintah DELETE_POST [ID].
 * I.S. Pengguna sudah login. Input ID dibaca dari mesin kata.
 * F.S. Post dihapus beserta comment tree-nya jika user adalah pemilik post.
 */
void HandleDeletePost(ListSubgroddit *listSub, ListManager *listMgr, ListKomentar *listKom, ListUser *listUser, User *currentUser);

#endif