#include "../../adt/subgrodit/subgrodit.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"
#include "../../adt/list_berkait/linked_list_user.h"

void CreateSubgrodditCommand(ListSubgroddit* LS, const char* name);

void ViewSubgrodditCommand(ListSubgroddit LS, ListUser LU, const char* name, const char* mode, const char* order);

void HandleCreateSubgrodditCommand(ListSubgroddit* LS);

void HandleViewSubgrodditCommand(ListSubgroddit* LS, ListUser* LU);

Subgroddit* SearchSubgrodditName(const char* name, ListSubgroddit LS);

char* GetCurrentSubgrodditID(ListSubgroddit LS);

char* FindUsernameById(ListUser LU, char* id);

ListPost SortListPost(ListPost posts, const char* mode, const char* order);

boolean IsSubgrodditExist(const char* name, ListSubgroddit LS);
