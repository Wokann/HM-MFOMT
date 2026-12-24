#pragma implementation "frisbee.hh"
#include "frisbee.hh"
#include "frisbee_core.hh"

UiTextSubstitution FrisbeeTextVariables::Lookup(u32 code)
{
    if (code == ARTICLE_NAME)
    {
        Article article(article_id);
        return UiTextSubstitution(true, FixedStr<31>(article.GetName()));
    }
    return UiTextSubstitution(false, FixedStr<31>());
}
