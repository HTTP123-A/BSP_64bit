// gui_manager_widget.h - the GUI manager (pages, mouse pointer) and the base of every widget: position, matrix, alpha, tree, life.
// The widgets of a page form a tree: children (+64h), parent (+70h), a scene node (+4Ch) that draws them. The game's library compares every iterator
// with end() and ends the program when it is bad; the loops below never go past their end, so these calls are left out.
// A function that calls itself goes through its game address, as every call here.
#pragma once
#include "gui_manager_widget/common.h"
#include "gui_manager_widget/manager.h"
#include "gui_manager_widget/widget.h"
