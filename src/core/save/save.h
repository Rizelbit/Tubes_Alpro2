#ifndef SAVE_H
#define SAVE_H

#include "../../adt/boolean.h"
#include "../../adt/list_berkait/linked_list_user.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/list_berkait/linked_list_post.h"
#include "../../adt/comment_tree/list_komentar.h"
#include "../../adt/graph/graph_social.h"
#include "../../adt/voting/voting.h"

/**
 * Menyimpan seluruh state program ke dalam folder yang ditentukan.
 * Jika folder belum ada, akan dibuatkan.
 */
void Save(char *folderName, ListUser lUser, ListSubgroddit lSub, ListKomentar lKom, SocialGraph pSocial, ListVote lVote);

#endif