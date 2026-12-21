#include "obj_palette_collection.hh"
#include "obj_palette_collection_storage.hh"

ObjPaletteCollection::ObjPaletteCollection(u8 const & count)
    : storage(new ObjPaletteCollectionStorage(count))
{
}

ObjPaletteCollection::ObjPaletteCollection() : storage(0)
{
}

ObjPaletteCollection::~ObjPaletteCollection()
{
    delete storage;
}

ObjPaletteCollectionEntry ObjPaletteCollection::Get() const
{
    if (storage != nullptr)
        return SelectObjCollectionEntry<ObjPaletteCollectionEntry, GetObjPaletteHandleReferenceCount>(
            *storage);
    return ObjPaletteCollectionEntry();
}
