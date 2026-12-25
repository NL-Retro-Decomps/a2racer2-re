// vecnorm.cpp: the order of things to draw. The file's name is not known; this one and the functions'
// names are ours.

// GLOBAL: SPEL 0x49b01c
extern int sort_sign;

struct SortItem {
    float x, y, z;
    float key;               // +0x0c
};

// FUNCTION: SPEL 0x454a60
int compare_keys(const SortItem *a, const SortItem *b)
{
    if (a->key < b->key)
        return sort_sign;
    return -(sort_sign * (a->key != b->key));
}
