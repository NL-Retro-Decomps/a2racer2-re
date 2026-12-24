// rd_main.cpp: small methods and functions of the road. The file is named by its __FILE__; the
// names are ours, and so is the class of the four getters.
#pragma auto_inline(off)

// FUNCTION: SPEL 0x443c40
void fn_443c40(int i);
// FUNCTION: SPEL 0x44c2f0
void fn_44c2f0(int i);

#pragma pack(push, 1)
class RoadPart {
public:
    int get_f76();
    int get_f86();
    int get_f66();
    int get_f96();
    void call_443c40(int i);
    void call_44c2f0(int i);

    char pad00[0x66];
    int f66;
    char pad6a[0xc];
    int f76;
    char pad7a[0xc];
    int f86;
    char pad8a[0xc];
    int f96;
};
#pragma pack(pop)

// FUNCTION: SPEL 0x444790
int RoadPart::get_f76()
{
    return f76;
}

// FUNCTION: SPEL 0x4447f0
int RoadPart::get_f86()
{
    return f86;
}

// FUNCTION: SPEL 0x444860
int RoadPart::get_f66()
{
    return f66;
}

// FUNCTION: SPEL 0x4448c0
int RoadPart::get_f96()
{
    return f96;
}

// FUNCTION: SPEL 0x444cd0
void RoadPart::call_443c40(int i)
{
    fn_443c40(i);
}

// FUNCTION: SPEL 0x444ce0
void RoadPart::call_44c2f0(int i)
{
    fn_44c2f0(i);
}
