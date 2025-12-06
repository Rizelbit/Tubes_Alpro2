#include "../../adt/subgrodit/subgrodit.h"
#include "../../adt/list_berkait/linked_list_subgroddit.h"

void CreateSubgrodditCommand(ListSubgroddit* LS, const char* name);

void ViewSubgrodditCommand(ListSubgroddit LS, const char* name, const char* mode, const char* order);

void HandleCreateSubgrodditCommand(ListSubgroddit* sg);

void HandleViewSubgrodditCommand(ListSubgroddit* sg);

Subgroddit* SearchSubgrodditName(const char* name, ListSubgroddit LS);

char* GetCurrentSubgrodditID(ListSubgroddit LS);

ListPost SortListPost(ListPost posts, const char* mode, const char* order);

boolean IsSubgrodditExist(const char* name, ListSubgroddit LS);
