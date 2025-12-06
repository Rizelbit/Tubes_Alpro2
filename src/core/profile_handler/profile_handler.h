#ifndef PROFILE_HANDLER_H
#define PROFILE_HANDLER_H

#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/graph/graph_social.h"
#include "../../adt/user/user.h"
#include "../../adt/comment_tree/list_komentar.h"

/**
 * Menangani perintah: PROFILE [USERNAME]
 * I.S. : Sembarang.
 * F.S. : Menampilkan profil lengkap user target (Username, Karma, Stats),
 * status follow (jika ada user login), dan 3 post terbaru.
 */
void HandleProfileCommand(ListUser *LU, ListSubgroddit *LS, ListKomentar *LK, SocialGraph *SG, User *currentUser);


#endif