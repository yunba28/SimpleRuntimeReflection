#pragma once

/*
* UTF8の文字列をUTF32の文字列で表現します
*/
#define SR2_UTEXT(_Text) U##_Text

/*
* NameをUTF32の文字列で表現します
*/
#define SR2_NAMEOF(_Name) SR2_UTEXT(#_Name)
