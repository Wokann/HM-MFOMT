    .text
    .global _start
_start:
.ifdef REGION_JP
    .incbin "baserom_jp.gba", 0x0, 0x3B50 - 0x0
    .word gText_NewGameStatus_YearSuffix
    .word gText_NewGameStatus_SeasonSeparator
    .word gText_NewGameStatus_DaySuffix
    .word gText_NewGameStatus_OpenParen
    .word gText_NewGameStatus_CloseParen
    .word gText_NewGameStatus_FarmSuffix
    .incbin "baserom_jp.gba", 0x3B68, 0x3F5C - 0x3B68
    .word gText_NewGameStatus_WriteDiary
    .word gText_NewGameStatus_ReadDiary
    .incbin "baserom_jp.gba", 0x3F64, 0x3F8C - 0x3F64
    .word gText_NewGameStatus_NoSavedData
    .incbin "baserom_jp.gba", 0x3F90, 0x3F94 - 0x3F90
    .word gText_NewGameHelp_Controls
    .incbin "baserom_jp.gba", 0x3F98, 0x3F9C - 0x3F98
    .word gText_NewGameHelp_ClockDisplay
    .incbin "baserom_jp.gba", 0x3FA0, 0x3FA4 - 0x3FA0
    .word gText_NewGameHelp_FaceDisplay
    .incbin "baserom_jp.gba", 0x3FA8, 0x3FC0 - 0x3FA8
    .word gText_NewGameHelp_NameDisplay
    .word gText_NewGameMenu_Blank
    .incbin "baserom_jp.gba", 0x3FC8, 0x40C8 - 0x3FC8
    .word gText_NewGameMenu2_SaveFailed
    .incbin "baserom_jp.gba", 0x40CC, 0x4204 - 0x40CC
    .word gText_NewGameMenu2_LoadFailed
    .incbin "baserom_jp.gba", 0x4208, 0x4860 - 0x4208
    .word gText_NewGameSave_LoadPrompt
    .word gText_NewGameMenu_Yes_2
    .word gText_NewGameMenu_No_2
    .incbin "baserom_jp.gba", 0x486C, 0x488C - 0x486C
    .word gText_NewGameStatus_NoSavedData
    .incbin "baserom_jp.gba", 0x4890, 0x48C0 - 0x4890
    .word gText_NewGameSave_OverwritePrompt
    .word gText_NewGameMenu_Yes_2
    .word gText_NewGameMenu_No_2
    .incbin "baserom_jp.gba", 0x48CC, 0x4F14 - 0x48CC
    .word gText_NewGameIdentity_PlayerPrefix
    .word gText_NewGameIdentity_FarmPrefix
    .word gText_NewGameIdentity_DogPrefix
    .incbin "baserom_jp.gba", 0x4F20, 0x513C - 0x4F20
    .word gText_NewGameIdentity_BirthMonthSuffix
    .word gText_NewGameIdentity_BirthDaySuffix
    .incbin "baserom_jp.gba", 0x5144, 0x54F4 - 0x5144
    .word gText_NewGameIdentity_PlayerName
    .word gText_NewGameIdentity_PlayerBirthday
    .word gText_NewGameIdentity_FarmName
    .word gText_NewGameIdentity_DogName
    .incbin "baserom_jp.gba", 0x5504, 0x57EC - 0x5504
    .word gText_NewGameIdentity_Confirm
    .word gText_NewGameIdentity_Yes
    .word gText_NewGameIdentity_No
    .incbin "baserom_jp.gba", 0x57F8, 0x5A1C - 0x57F8
    .word gText_NewGameNameEntry_Placeholder
    .incbin "baserom_jp.gba", 0x5A20, 0x5E00 - 0x5A20
    .word gText_NewGameNameEntry_NameLabel
    .incbin "baserom_jp.gba", 0x5E04, 0x65E4 - 0x5E04
    .word gText_NewGameNameEntry_Page1Buttons
    .incbin "baserom_jp.gba", 0x65E8, 0x6600 - 0x65E8
    .word gText_NewGameNameEntry_Page2Buttons
    .incbin "baserom_jp.gba", 0x6604, 0x6660 - 0x6604
    .word gText_NewGameNameEntry_Page3Buttons
    .incbin "baserom_jp.gba", 0x6664, 0x7044 - 0x6664
    .word gText_NewGameNameEntry_Confirm
    .word gText_NewGameNameEntry_Yes
    .word gText_NewGameNameEntry_No
    .incbin "baserom_jp.gba", 0x7050, 0x11904 - 0x7050
    .word gText_LoadError
    .incbin "baserom_jp.gba", 0x11908, 0x11A48 - 0x11908
    .word gText_AnimalMemorial_LineBreak
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_jp.gba", 0x11A50, 0x11B58 - 0x11A50
    .word gText_AnimalMemorial_LineBreak
    .incbin "baserom_jp.gba", 0x11B5C, 0x11B60 - 0x11B5C
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_jp.gba", 0x11B64, 0x11C58 - 0x11B64
    .word gText_AnimalMemorial_LineBreak
    .incbin "baserom_jp.gba", 0x11C5C, 0x11C60 - 0x11C5C
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_jp.gba", 0x11C64, 0x11D68 - 0x11C64
    .word gText_AnimalMemorial_LineBreak
    .incbin "baserom_jp.gba", 0x11D6C, 0x11D70 - 0x11D6C
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_jp.gba", 0x11D74, 0x15148 - 0x11D74
    .word gText_AnimalMemorial_LineBreak
    .word gText_AnimalMemorial_Continue
    .word gText_AnimalMemorial_PageBreak
    .word gText_AnimalMemorial_Header
    .incbin "baserom_jp.gba", 0x15158, 0x1515C - 0x15158
    .word gText_AnimalMemorial_FarmSuffix
    .word gText_AnimalMemorial_PassedAway
    .word gText_AnimalMemorial_NamesIntro
    .word gText_AnimalMemorial_PrayerIntro
    .word gText_AnimalMemorial_PrayerEnding
    .incbin "baserom_jp.gba", 0x15170, 0x15628 - 0x15170
    .word gText_AnimalMemorial_LineBreak
    .word gText_AnimalMemorial_Continue
    .word gText_AnimalMemorial_PageBreak
    .word gText_AnimalMemorial_Header
    .incbin "baserom_jp.gba", 0x15638, 0x1563C - 0x15638
    .word gText_AnimalMemorial_FarmSuffix
    .word gText_AnimalMemorial_PassedNaturalLife
    .word gText_AnimalMemorial_NamesIntro
    .word gText_AnimalMemorial_PrayerIntro
    .word gText_AnimalMemorial_PrayerEnding
    .incbin "baserom_jp.gba", 0x15650, 0x3B6CC - 0x15650
    .word gText_SceneTextVariables_GreedyWitch
    .incbin "baserom_jp.gba", 0x3B6D0, 0x3B718 - 0x3B6D0
    .word gText_EmptyUiLabel
    .incbin "baserom_jp.gba", 0x3B71C, 0x3B794 - 0x3B71C
    .word gText_UnnamedSetting
    .incbin "baserom_jp.gba", 0x3B798, 0xE0DC4 - 0x3B798
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .incbin "baserom_jp.gba", 0xE0DD0, 0xE19D8 - 0xE0DD0
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .incbin "baserom_jp.gba", 0xE19E4, 0xEDA1C - 0xE19E4
.else
    .incbin "baserom_us.gba", 0x0, 0x3B38 - 0x0
    .word gText_NewGameMenu2_Year
    .word gText_NewGameStatus_SeasonSeparator
    .word gText_NewGameStatus_DaySuffix
    .word gText_NewGameStatus_OpenParen
    .word gText_NewGameStatus_CloseParen
    .word gText_NewGameStatus_FarmSuffix
    .incbin "baserom_us.gba", 0x3B50, 0x3F44 - 0x3B50
    .word gText_NewGameStatus_WriteDiary
    .word gText_NewGameStatus_ReadDiary
    .incbin "baserom_us.gba", 0x3F4C, 0x3F74 - 0x3F4C
    .word gText_NewGameStatus_NoSavedData
    .incbin "baserom_us.gba", 0x3F78, 0x3F7C - 0x3F78
    .word gText_NewGameHelp_Controls
    .incbin "baserom_us.gba", 0x3F80, 0x3F84 - 0x3F80
    .word gText_NewGameHelp_ClockDisplay
    .incbin "baserom_us.gba", 0x3F88, 0x3F8C - 0x3F88
    .word gText_NewGameMenu2_FaceHelp
    .incbin "baserom_us.gba", 0x3F90, 0x3FA8 - 0x3F90
    .word gText_NewGameMenu2_NameHelp
    .word gText_NewGameMenu_Blank
    .incbin "baserom_us.gba", 0x3FB0, 0x40B0 - 0x3FB0
    .word gText_NewGameMenu2_SaveFailed
    .incbin "baserom_us.gba", 0x40B4, 0x41EC - 0x40B4
    .word gText_NewGameMenu2_LoadFailed
    .incbin "baserom_us.gba", 0x41F0, 0x4848 - 0x41F0
    .word gText_NewGameSave_LoadPrompt
    .word gText_NewGameMenu_Yes_2
    .word gText_NewGameMenu_No_2
    .incbin "baserom_us.gba", 0x4854, 0x4874 - 0x4854
    .word gText_NewGameStatus_NoSavedData
    .incbin "baserom_us.gba", 0x4878, 0x48A8 - 0x4878
    .word gText_NewGameSave_OverwritePrompt
    .word gText_NewGameMenu_Yes_2
    .word gText_NewGameMenu_No_2
    .incbin "baserom_us.gba", 0x48B4, 0x4EFC - 0x48B4
    .word gText_NewGameIdentity_PlayerPrefix
    .word gText_NewGameIdentity_FarmPrefix
    .word gText_NewGameIdentity_DogPrefix
    .incbin "baserom_us.gba", 0x4F08, 0x510C - 0x4F08
    .word gText_NewGameIdentity_BirthdaySeparator
    .incbin "baserom_us.gba", 0x5110, 0x5508 - 0x5110
    .word gText_NewGameIdentity_PlayerName
    .word gText_NewGameIdentity_PlayerBirthday
    .word gText_NewGameIdentity_FarmName
    .word gText_NewGameIdentity_DogName
    .incbin "baserom_us.gba", 0x5518, 0x5954 - 0x5518
    .word gText_NewGameIdentity_Confirm
    .word gText_NewGameIdentity_Yes
    .word gText_NewGameIdentity_No
    .incbin "baserom_us.gba", 0x5960, 0x5B84 - 0x5960
    .word gText_NewGameNameEntry_Placeholder
    .incbin "baserom_us.gba", 0x5B88, 0x5F68 - 0x5B88
    .word gText_NewGameNameEntry_NameLabel
    .incbin "baserom_us.gba", 0x5F6C, 0x6744 - 0x5F6C
    .word gText_NewGameNameEntry_Page1Buttons
    .incbin "baserom_us.gba", 0x6748, 0x6760 - 0x6748
    .word gText_NewGameNameEntry_Page2Buttons
    .incbin "baserom_us.gba", 0x6764, 0x67C0 - 0x6764
    .word gText_NewGameNameEntry_Page2Buttons
    .incbin "baserom_us.gba", 0x67C4, 0x7090 - 0x67C4
    .word gText_NewGameNameEntry_Confirm
    .word gText_NewGameNameEntry_Yes
    .word gText_NewGameNameEntry_No
    .incbin "baserom_us.gba", 0x709C, 0x11950 - 0x709C
    .word gText_LoadError
    .incbin "baserom_us.gba", 0x11954, 0x11A94 - 0x11954
    .word gText_AnimalMemorial_LineBreak
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_us.gba", 0x11A9C, 0x11BA4 - 0x11A9C
    .word gText_AnimalMemorial_LineBreak
    .incbin "baserom_us.gba", 0x11BA8, 0x11BAC - 0x11BA8
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_us.gba", 0x11BB0, 0x11CA4 - 0x11BB0
    .word gText_AnimalMemorial_LineBreak
    .incbin "baserom_us.gba", 0x11CA8, 0x11CAC - 0x11CA8
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_us.gba", 0x11CB0, 0x11DB4 - 0x11CB0
    .word gText_AnimalMemorial_LineBreak
    .incbin "baserom_us.gba", 0x11DB8, 0x11DBC - 0x11DB8
    .word gText_AnimalMemorial_Continue
    .incbin "baserom_us.gba", 0x11DC0, 0x1529C - 0x11DC0
    .word gText_AnimalMemorial_LineBreak
    .word gText_AnimalMemorial_Continue
    .word gText_AnimalMemorial_PageBreak
    .word gText_AnimalMemorial_Header
    .incbin "baserom_us.gba", 0x152AC, 0x152B0 - 0x152AC
    .word gText_AnimalMemorial_FarmLost
    .word gText_AnimalMemorial_AnimalLoss
    .word gText_AnimalMemorial_PrayerIntro
    .word gText_AnimalMemorial_PrayerSubject
    .word gText_AnimalMemorial_PrayerEnding
    .incbin "baserom_us.gba", 0x152C4, 0x157B4 - 0x152C4
    .word gText_AnimalMemorial_LineBreak
    .word gText_AnimalMemorial_Continue
    .word gText_AnimalMemorial_PageBreak
    .word gText_AnimalMemorial_NaturalDeathToday
    .incbin "baserom_us.gba", 0x157C4, 0x157C8 - 0x157C4
    .word gText_AnimalMemorial_NaturalDeathLost
    .word gText_AnimalMemorial_AnimalLoss
    .word gText_AnimalMemorial_NaturalDeathPrayer
    .word gText_AnimalMemorial_HappyLife
    .word gText_AnimalMemorial_NaturalDeathBlessing
    .incbin "baserom_us.gba", 0x157DC, 0x3B858 - 0x157DC
    .word gText_SceneTextVariables_GreedyWitch
    .incbin "baserom_us.gba", 0x3B85C, 0x3B8A4 - 0x3B85C
    .word gText_EmptyUiLabel
    .incbin "baserom_us.gba", 0x3B8A8, 0x3B920 - 0x3B8A8
    .word gText_UnnamedSetting
    .incbin "baserom_us.gba", 0x3B924, 0xE12B4 - 0x3B924
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .incbin "baserom_us.gba", 0xE12C0, 0xE1EC8 - 0xE12C0
    .word gText_HelpMenu_Crops
    .word gText_HelpMenu_Animals
    .word gText_HelpMenu_UsefulTips
    .incbin "baserom_us.gba", 0xE1ED4, 0xEDF0C - 0xE1ED4
.endif
