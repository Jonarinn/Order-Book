#pragma once

#include <cstddef>
using namespace std;

struct ListHook {
  ListHook *Prev{nullptr};
  ListHook *Next{nullptr};
};

template <typename T> T *GetParent(ListHook *Hook, size_t Offset) {
  if (!Hook)
    return nullptr;

  // Treat the memory address as raw bytes
  std::byte *RawAddress = reinterpret_cast<std::byte *>(Hook);

  // Slide the pointer backward by the calculated offset
  std::byte *ParentAddress = RawAddress - Offset;

  // Cast the raw memory back into the typed object
  return reinterpret_cast<T *>(ParentAddress);
}

template <typename T, size_t HookOffset> class IntrusiveList {

private:
  ListHook *Head{nullptr};

  ListHook *ExtractHook(T *Item) {
    std::byte *RawAddress = reinterpret_cast<std::byte *>(Item);
    return reinterpret_cast<ListHook *>(RawAddress + HookOffset);
  }

public:
  IntrusiveList() = default;

  void PushFront(T *Item) {
    if (!Item)
      return;

    ListHook *ItemHook = ExtractHook(Item);

    ItemHook->Next = Head;
    ItemHook->Prev = nullptr;

    if (Head) {
      Head->Prev = ItemHook;
    }

    Head = ItemHook;
  }

  void Remove(T *Item) {
    if (!Item)
      return;

    ListHook *ItemHook = ExtractHook(Item);

    if (ItemHook->Prev) {
      ItemHook->Prev->Next = ItemHook->Next;
    } else {
      Head = ItemHook->Next;
    }

    if (ItemHook->Next) {
      ItemHook->Next->Prev = ItemHook->Prev;
    }

    ItemHook->Prev = nullptr;
    ItemHook->Next = nullptr;
  }

  template <typename Func> void Traverse(Func Callback) const {
    ListHook *Current = Head;

    while (Current != nullptr) {
      // Recover the typed object pointer from the raw hook
      T *Item = GetParent<T>(Current, HookOffset);

      Callback(Item);

      Current = Current->Next;
    }
  }
};