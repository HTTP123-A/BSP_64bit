// list_places.h - what the library's std::list does for its callers: a place in a list goes in and out as two words, the list and the node, and is checked. string_lists.h comes first.
#pragma once

namespace text {
template <class T> struct ListPlace { Ref<List<T>> list; Ref<typename List<T>::Node> node; };
template <class T> ListPlace<T>* eraseAt(List<T>* l, ListPlace<T>* next, List<T>* listOfNode, typename List<T>::Node* node) {   // the end is a fault, too
    if (!listOfNode || node == listOfNode->head.get()) complain();
    setRef(next->node, l->erase(node));
    setRef(next->list, listOfNode);
    return next;
}
template <class T> List<T>* copyOf(List<T>* l, const List<T>* from) {
    l->construct();
    for (const T& item : *from) l->append(item);
    return l;
}
template <class T> typename List<T>::Node* newNode(u32 next, u32 previous, const T* value) {                             // not yet linked
    auto* node = static_cast<typename List<T>::Node*>(allocate(sizeof(typename List<T>::Node)));
    node->next.address = next;
    node->previous.address = previous;
    Element<T>::copy(node->value, *value);
    return node;
}
}  // namespace text
