#include "scene.h"

// 創建一個Menu根Root
MenuItem* createMenuRoot(int index, const char *title, MenuItemType type) {

    MenuItem *item = (MenuItem *)malloc(sizeof(MenuItem));

    item->index = index;
    item->title = strdup(title);
    item->title_id = 0;
    item->type = type;
    item->focus  = 0;
    item->indent = 0;
    item->root   = 1;
    item->parent = NULL;
    item->child  = NULL;
    item->next   = NULL;
    item->retMenu = NULL;
    item->isExpanded = 1;

    return item;
}

// 創建一個Menu選項
MenuItem* createMenuItem(int index, const char *title, MenuItemType type) {

    MenuItem *item = (MenuItem *)malloc(sizeof(MenuItem));

    item->index = index;
    item->title = strdup(title);
    item->title_id = 0;
    item->type  = type;
    item->focus  = 0;
    item->indent = 0;
    item->root   = 0;
    item->parent = NULL;
    item->child  = NULL;
    item->next   = NULL;
    item->retMenu = NULL;
    item->isExpanded = 0;

    return item;
}

// 創建一個Menu 子選項(Group) indent = 1 判斷 標題前綴 "- " 使用
MenuItem* createSubMenuItem(int index, const char *title, MenuItemType type) {

    MenuItem *item = (MenuItem *)malloc(sizeof(MenuItem));

    item->index = index;
    item->title = strdup(title);
    item->title_id = 0;
    item->type = type;
    item->focus  = 0;
    item->indent = 1;     // "- title"
    item->root   = 0;
    item->parent = NULL;
    item->child  = NULL;
    item->next   = NULL;
    item->retMenu = NULL;
    item->isExpanded = 0;

    return item;
}

void destroyMenuItem(MenuItem *menu) {

    if (menu == NULL) {
        return;
    }

    // 釋放所有子選項
    MenuItem *child = menu->child;
    while (child != NULL) {
        MenuItem *nextChild = child->next;
        destroyMenuItem(child);
        child = nextChild;
    }

    // 釋放選項標題
    if (menu->title != NULL) {
        free(menu->title);
    }

    // 釋放選項本身
    free(menu);
}

// 添加子Menu選項
void addChildMenuItem(MenuItem *parent, MenuItem *child) {

    if (parent->type != MENU_GROUP) {
        printf("You can only add sub-options to group options\n");
        return;
    }

    child->parent = parent;

    if (parent->child == NULL) {
        parent->child = child;
    } else {
        MenuItem *lastChild = parent->child;
        while (lastChild->next != NULL) {
            lastChild = lastChild->next;
        }
        lastChild->next = child;
    }
}

// 印出Menu
void printMenu(MenuItem *menu, int indent) {

    while (menu != NULL) {

        for (int i = 0; i < indent; ++i) {
            printf("  ");
        }
        printf("[%d] %s\n", menu->index, menu->title);

        if (menu->type == MENU_GROUP && menu->isExpanded) {
            printMenu(menu->child, indent + 1);
        }

        menu = menu->next;
    }
}

// 重新整理 Menu 裡面每個選項的 Index (隨著Group的展開/收折,index需要重新分配)
uint32_t RefreshMenuIndex(MenuItem *menu) {

    static uint32_t index;

    if (menu->parent == NULL) {
        index = 0;
    }

    while (menu != NULL) {
        menu->index = index;
        index++;

        if (menu->type == MENU_GROUP && menu->isExpanded) {
            RefreshMenuIndex(menu->child);
        }
        menu = menu->next;
    }

    return index;
}

// 透過輸入 index 取得該 MenuItem 實體
MenuItem* getMenuItemByIndex(MenuItem *menu, uint32_t index) {

    if (menu == NULL) {
        return NULL;
    }

    if (menu->index == index) {
        return menu;
    }

    // 先檢查子Menu, 如果在Group裡面先確認是否為展開狀態
    if (menu->type == MENU_GROUP && menu->isExpanded) {
        MenuItem *result = getMenuItemByIndex(menu->child, index);
        if (result != NULL) {
            return result;
        }
    }

    // 再檢查兄弟Menu
    return getMenuItemByIndex(menu->next, index);
}

// 將 Menu 裡面指定 index 選項設定為 Focus 狀態
void setFocusToMenuItemByIndex(MenuItem *menu, uint32_t index){

    while (menu != NULL) {

        if (menu->index == index) {
            menu->focus = 1;
        } else {
            menu->focus = 0;
        }

        if (menu->type == MENU_GROUP && menu->isExpanded) {
            setFocusToMenuItemByIndex(menu->child, index);
        }
        menu = menu->next;
    }
}

// 將Group選項展開/收折
void toggleGroup(MenuItem *group) {

    if (group->type == MENU_GROUP) {
        group->isExpanded = !group->isExpanded;
    }
}

// 透過輸入 title 取得該 MenuItem 實體
MenuItem *get_MenuItemByTitle(MenuItem *menu, char* title){

    if (menu == NULL) {
        return NULL;
    }

    if (strcmp(menu->title, title) == 0) {
        return menu;
    }

    // 先檢查子Menu, 如果在Group裡面先確認是否為展開狀態
    if (menu->type == MENU_GROUP && menu->isExpanded) {
        MenuItem *result = get_MenuItemByTitle(menu->child, title);
        if (result != NULL) {
            return result;
        }
    }

    // 再檢查兄弟Menu
    return get_MenuItemByTitle(menu->next, title);
}
