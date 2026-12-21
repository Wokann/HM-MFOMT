#ifndef NPC_COLLECTION_HH
#define NPC_COLLECTION_HH

#include "prelude.h"
#include "constants/calendar.h"

// ROM birthday bytes use season in bits 0-1 and a one-based day in bits 2-6.
// The two bytes after the alternate date are natural record alignment.
// Table dates store days 1-30; GameDate stores days 0-29. The encoded
// member allows the shared birthday constants to initialize ROM data.
union PACKED CharacterBirthdayDate {
    u8 encoded;
    struct PACKED {
        Season season : 2;
        u8 day : 5;
    } fields;
};

struct CharacterNameEntry
{
    char const * text;
    CharacterBirthdayDate birthday_code;
    CharacterBirthdayDate alternate_birthday_code;
};


extern char const gText_CharacterName_Lillia[];
extern char const gText_CharacterName_Rick[];
extern char const gText_CharacterName_Popuri[];
extern char const gText_CharacterName_Barley[];
extern char const gText_CharacterName_May[];
extern char const gText_CharacterName_Saibara[];
extern char const gText_CharacterName_Gray[];
extern char const gText_CharacterName_Duke[];
extern char const gText_CharacterName_Manna[];
extern char const gText_CharacterName_Basil[];
extern char const gText_CharacterName_Anna[];
extern char const gText_CharacterName_Mary[];
extern char const gText_CharacterName_Thomas[];
extern char const gText_CharacterName_Harris[];
extern char const gText_CharacterName_Ellen[];
extern char const gText_CharacterName_Stu[];
extern char const gText_CharacterName_Jeff[];
extern char const gText_CharacterName_Sasha[];
extern char const gText_CharacterName_Karen[];
extern char const gText_CharacterName_Doctor[];
extern char const gText_CharacterName_Elli[];
extern char const gText_CharacterName_Carter[];
extern char const gText_CharacterName_Cliff[];
extern char const gText_CharacterName_Doug[];
extern char const gText_CharacterName_Ann[];
extern char const gText_CharacterName_Kai[];
extern char const gText_CharacterName_Gotz[];
extern char const gText_CharacterName_Zack[];
extern char const gText_CharacterName_Won[];
extern char const gText_CharacterName_Gourmet[];
extern char const gText_CharacterName_HarvestGoddess[];
extern char const gText_CharacterName_Kappa[];
extern char const gText_CharacterName_Van[];
extern char const gText_CharacterName_LouOrRuby[];
extern char const gText_CharacterName_Staid[];
extern char const gText_CharacterName_Nappy[];
extern char const gText_CharacterName_Bold[];
extern char const gText_CharacterName_Chef[];
extern char const gText_CharacterName_Aqua[];
extern char const gText_CharacterName_Hoggy[];
extern char const gText_CharacterName_Timid[];
extern CharacterNameEntry const gCharacterNameEntries[];

#endif // NPC_COLLECTION_HH
