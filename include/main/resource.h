#ifndef MAIN_RESOURCE_H
#define MAIN_RESOURCE_H

/* Included by game.h */

typedef ResourceList<ModelData> ModelFile;

class ResourceTable : public ModelFile
{
public:
    ResourceTable();
    ~ResourceTable();
    ModelFile* func_8003183C(void* data); /* add */
    ModelFile* func_80031D18(ModelFile* file); /* remove */
    ModelFile* func_80031CF8(u32 id);                       /* find */
    void* operator new(size_t size) { return malloc3(size); }
    void operator delete(void* ptr);
};

extern ResourceTable* D_800C7664;

class Resource : public ResourceRef<ModelData>
{
public:
    Material* materials; /* own copy, NULL: the ones of the file */

    Resource();
    Resource(Material* newMaterials) { materials = newMaterials; }
    ~Resource();
    ModelFile* func_80031C04(ModelFile* table, u32 id); /* load */
    ModelFile* func_80031BB4(ModelFile* table); /* free */
    s32 func_80031B10();                           /* copy the colors: they can be changed */
    void Load(u32 id) { func_80031C04(D_800C7664, id); }
    ModelFile* Free() { return func_80031BB4(D_800C7664); }
    ModelData* GetModel();
    void SetColor(s32 part, u8 r, u8 g, u8 b)
    {
        if (materials != NULL)
        {
            ((u8*)materials)[part * 8] = r;
            ((u8*)materials)[part * 8 + 1] = g;
            ((u8*)materials)[part * 8 + 2] = b;
        }
    }
    void Draw(void* ot, s32 pri)
    {
        if (info != NULL)
        {
            func_80046D5C(info, (ZTable*)ot, pri, materials);
        }
    }
};

#endif /* MAIN_RESOURCE_H */
