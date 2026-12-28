/*
* SA2 Mod Loader
* SA2 variables.
*/
#ifndef SA2MODLOADER_VARIABLES_H
#define SA2MODLOADER_VARIABLES_H

#include "MemAccess.h"
#include "SA2StructsNew.h"

#pragma region Ninja

#pragma region njMatrix

DataPointer(NJS_MATRIX*, _nj_current_matrix_ptr_, 0x01A557FC);
DataPointer(NJS_MATRIX*, _nj_max_stack_ptr, 0x02670588);
DataPointer(NJS_MATRIX*, _nj_base_matrix_ptr_, 0x0267053C);

DataPointer(NJS_MATRIX, _nj_unit_matrix_, 0x025F02A0);

#pragma endregion

#pragma region njEffect

DataPointer(Sint8, _nj_fog_enable_, 0x025EFFCC);

#pragma endregion

#pragma region njSystem

DataPointer(Uint32, _nj_constant_attr_and_, 0x025F0268);
DataPointer(Uint32, _nj_constant_attr_or_, 0x025F02D4);
DataPointer(Uint32, _nj_control_3d_flag_, 0x025F02D8);
DataPointer(Uint32, _nj_cnk_blend_mode_, 0x025F0264);

#pragma endregion

#pragma region njMotion

DataPointer(MOTLINKINFO, _nj_motionlink_info_, 0x01D19BFC);
DataPointer(MOTLINKINFO, _nj_shapelink_info_, 0x01D19BF8);

DataArray(OBJMOTINFO, _nj_objmotion_info_, 0x01D19C00, 2);
DataPointer(MOTINFO*, _nj_motinfo_ptr_, 0x025EFE54);
DataArray(MOTINFO, _nj_motion_info_, 0x025EFE60, 2);
DataPointer(SHAPEINFO*, _nj_shapeinfo_ptr_, 0x01D19C5C);
DataArray(SHAPEINFO, _nj_shape_info_, 0x01D19C60, 2);

DataPointer(CNKMODELFUNC, _nj_motion_callback_, 0x01A55834);
DataPointer(GNJMODELFUNC, _gj_motion_callback_, 0x01D19C48);

#pragma endregion

#pragma region njTexture

DataPointer(NJS_TEXMANAGE*, _nj_texmanage, 0x02670590);
DataPointer(Int, _nj_texmanagesize, 0x0267058C);
DataPointer(NJS_TEXSYSTEM*, _nj_texsys, 0x025F0278);
DataPointer(Int, _nj_texsyssize, 0x025EFFE0);
DataPointer(Uint32, _nj_tex_count, 0x025F0260);

DataPointer(NJS_TEXERRSTAT, _nj_texerr_, 0x025F0280);

#pragma endregion

#pragma endregion

#pragma region Game

DataArray(Uint32, SWDATAE, 0x01DEFAB0, 8);

#pragma region advertise

DataPointer(task*, efMsgTp, 0x01AEFD50);

DataPointer(AdvertiseData, AdvaData, 0x01D7BB10);

DataPointer(Int, IngameFlag, 0x01A559E8);
DataPointer(Bool, showMenuControls, 0x01AEE2FC);

DataPointer(StoryMainMenuData, MENUDATA_STORYMAIN, 0x01D1BB20);
DataPointer(StoryMainMenuData*, pMenuStoryMain, 0x00C77F0C);
DataPointer(STORYMAIN, storyMain, 0x01A4C028);

DataPointer(ScreenEffectMenuData, MENUDATA_SCREENEFFECT, 0x01D7BAE0);
DataPointer(ScreenEffectMenuData*, pMenuScreenEffect, 0x00C77F44);

DataPointer(StageMapMenuData, MENUDATA_STAGEMAP, 0x01D1BEA0);
DataPointer(StageMapMenuData*, pMenuStageMap, 0x00C77F08);
DataPointer(STAGEMAP, stageMap, 0x01A4A960);

DataArray(Sint32, stageMap_RankPvrs, 0x00C75290, 6);

DataPointer(Sint8, stageMapSelectedLevel, 0x01D1BF08);
DataPointer(Sint32, stageMapCanSelect, 0x01D1BEC8);
DataArray(stageMapLevelInfo, stageMapLevels, 0x00C75078, 33);

DataPointer(Float, stageMapColumnOffset, 0x01AEE764);

#pragma endregion

#pragma region stagename

DataPointer(NJS_TEXLIST*, texlist_stagename, 0x01A5A284);
DataPointer(NJS_TEXLIST, texlist_missiontex, 0x01738D90);
DataPointer(NJS_TEXLIST, texlist_missiontex2, 0x01738DB0);

#pragma endregion

#pragma region game

DataArray(SEQ_SECTION, seqSectionStoryHero, 0x0173A148, 46);
DataArray(SEQ_SECTION, seqSectionStoryDark, 0x0173A370, 44);
DataArray(SEQ_SECTION, seqSectionStoryLast, 0x0173A580, 8);

DataArray(SEQ_SECTION, seqSectionBossHero, 0x0173A634, 9);
DataArray(SEQ_SECTION, seqSectionBossDark, 0x0173A698, 9);
DataArray(SEQ_SECTION, seqSectionBossLast, 0x0173A708, 19);

DataArray(SEQ_SECTION, seqSectionIntroDC, 0x0173A7EC, 2);
DataArray(SEQ_SECTION, seqSectionIntroGC, 0x0173A5E0, 2);

DataPointer(Sint32, CurrentSeqSection, 0x01A4C2DC);
DataPointer(SEQ_DATA, SeqData, 0x01DEB300);

DataPointer(SAVE_DATA, saveData, 0x01DEC600);

DataPointer(Bool, AsynNowLoading, 0x0174B48C);
DataPointer(char, byte_93BEB2, 0x0093BEB2);

DataPointer(Sint32, gmCurrentScreen, 0x01DD92A0);
DataPointer(Sint8, PoseEffectFlag, 0x0174AFFD);

DataPointer(Sint8, gm2PMode, 0x0174AFDE);
DataPointer(Sint8, gmSplitScreen, 0x0174AFE0);
DataPointer(Sint8, gmTrialStatus, 0x0174AFC0);
DataPointer(Sint8, gmMission, 0x0174AFE3);
DataArray(Sint8, gmAltCos, 0x0174B013, 2);
DataArray(Sint8, gmAltChr, 0x0174B015, 2);
DataArray(Sint16, gmNumPlayer, 0x0174B024, 2);
DataArray(Sint16, gmNumRing, 0x0174B028, 2);
DataPointer(Uint32, gmTotalRings, 0x0174B05C);

DataPointer(Int, gmPlayer1, 0x01934B80);
DataPointer(Int, gmPlayer2, 0x01934BE4);

DataArray(Sint16, gmBtlWinNum, 0x0174B034, 2);

DataPointer(Uint32, gmGlobalTimer, 0x0174B038);
DataPointer(Uint32, gmTimer, 0x0174B03C);

DataPointer(GM_TIME, gmTime, 0x0174AFDB);

DataPointer(Int, gmGlobalMode, 0x0174B040);
DataPointer(Int, gmNextGlobalMode, 0x0174B044);

DataPointer(Int, gmCurrentStageNum, 0x01934B70);

DataPointer(Sint8, gmCurrentRank, 0x0174B001);

// Show the "Licensed by Nintendo" text in the opening credits.
DataPointer(Sint8, opNintendo, 0x0174B023);

#pragma endregion

#pragma region task

DataArray(task*, playertp, 0x01DEA6E0, 8);
DataArray(taskwk*, playertwp, 0x01DEA6C0, 8);
DataArray(motionwk*, playermwp, 0x01DE95E0, 8);
DataArray(playerwk*, playerpwp, 0x01DE9600, 8);

#pragma endregion

#pragma region sound

DataPointer(SEWORK*, sework, 0x01A55874);

DataPointer(SE_ENTRY, MetalHarborSeEntry, 0x0089F348);
DataPointer(SE_ENTRY, GreenHillSeEntry, 0x008A1010);
DataPointer(SE_ENTRY, GreenForestSeEntry, 0x008A0F60);
DataPointer(SE_ENTRY, CityEscapeSeEntry, 0x008A0FF8);
DataPointer(SE_ENTRY, MeteorHerdSeEntry, 0x008A1610);

#pragma endregion

#pragma region camera

DataArray(CameraPosWork*, pCameraPos, 0x01DD92B0, 4);

#pragma endregion

#pragma region player

DataArray(GM_START_POSANG, startPosSonic1P, 0x01746F20, 21);

DataArray(MML_MODELTABLE, playermdl, 0x01DE9620, 532);
DataArray(MML_MOTIONTABLE, playermtn, 0x01DEA700, 300);

#pragma endregion

#pragma region event

DataPointer(Int, evCurrent, 0x01DB0FCC);
DataPointer(Int, meCurrent, 0x01945718);

DataPointer(EVENT_SCRIPT*, meMsgData, 0x019456B4);
DataArray(EVENT_SCRIPT, evMsgBuffer, 0x0259FE20, 3);
DataPointer(Int, meMsgNum, 0x019456B0);

#pragma endregion

#pragma region file_ctl

DataArray(Sint8, FileBuffer, 0x01DEFE20, 0xC000);

DataArray(fcModules, fcModuleList, 0x0173A9A0, 77);
DataPointer(fcModuleInfo, pfo, 0x019420FC0);

#pragma endregion

#pragma region Texture Lists
#pragma region Texture List Tables

DataArray(NJS_TEXLIST*, gTexlists_goalobj, 0x00B4D28C, 7);
DataArray(NJS_TEXLIST*, gTexlists_shard, 0x00B42860, 6);
DataArray(NJS_TEXLIST*, gTexlists_itembox, 0x00B49408, 6);
DataArray(NJS_TEXLIST*, gTexlists_itemboxair, 0x00B4878C, 4);

DataArray(NJS_TEXLIST*, gTexlists_bunchin, 0x00B17BA0, 5);
DataArray(NJS_TEXLIST*, gTexlists_ironball2, 0x00B3D128, 4);

DataArray(NJS_TEXLIST*, gTexlists_3spring, 0x00B1DF20, 2);
DataArray(NJS_TEXLIST*, gTexlists_dynamite, 0x00B19A48, 5);
DataArray(NJS_TEXLIST*, gTexlists_udreel, 0x00B12A00, 2);
DataArray(NJS_TEXLIST*, gTexlists_chaopipe, 0x00B1D3F0, 2);

DataArray(NJS_TEXLIST*, gTexlists_messenger, 0x00B587C0, 4);

DataArray(NJS_TEXLIST*, gTexlists_levupdai, 0x00B1FE08, 5);

DataArray(NJS_TEXLIST*, gTexlists_knudai, 0x00B0EC70, 2);
DataArray(NJS_TEXLIST*, gTexlists_knudai_ashiba, 0x00B1000C, 3);
DataArray(NJS_TEXLIST*, gTexlists_knudai_warphole, 0x00B14EE0, 4);
DataArray(NJS_TEXLIST*, gTexlists_knudai_door, 0x00B146C0, 4);

DataArray(NJS_TEXLIST*, gTexlists_ori, 0x00B3EBDC, 5);

DataArray(NJS_TEXLIST*, gTexlists_contwood, 0x00B46E80, 5);
DataArray(NJS_TEXLIST*, gTexlists_contiron, 0x00B36738, 5);
DataArray(NJS_TEXLIST*, gTexlists_solidbox, 0x00B11D50, 2);

DataArray(NJS_TEXLIST*, gTexlists_contchao, 0x00B16050, 6);
DataArray(NJS_TEXLIST*, gTexlists_chaokey, 0x00B0B110, 2);

DataArray(NJS_TEXLIST*, gTexlists_efftex, 0x00B53338, 13);

DataArray(NJS_TEXLIST*, gTexlists_rocket, 0x00B36C5C, 6);
DataArray(NJS_TEXLIST*, gTexlists_rocketmissile, 0x00B43F38, 7);
DataArray(NJS_TEXLIST*, gTexlists_skull, 0x00B43F38, 2);

DataArray(NJS_TEXLIST*, gTexlists_schbox, 0x00B0B980, 3);

DataArray(NJS_TEXLIST*, gTexlists_ring, 0x00B14690, 4);

#pragma region Stage Specific

DataArray(NJS_TEXLIST*, gTexlists_testmap01_comobj, 0x009A16C8, 18);

DataArray(NJS_TEXLIST*, gTexlists_t_prison_comobj, 0x0104BC98, 16);

DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_comobj, 0x00AEC428, 14);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_missile, 0x00AFBD50, 8);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_container, 0x00AE36A8, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_containerb, 0x00AE6720, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_missilebridge, 0x00AF25BC, 5);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_slider, 0x00AE7B50, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_sobj, 0x00AECC28, 6);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_cloud, 0x00AE05AC, 3);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_rader, 0x00AF13EC, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_signal, 0x00AE2AD0, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_container0, 0x00AE5164, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_boab, 0x00AFB170, 6);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_pickup, 0x00AE4468, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_truck, 0x00AE93E0, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_kamome, 0x00AFA478, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_stopper, 0x00AE49EC, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_tank, 0x00AE174C, 2);
DataArray(NJS_TEXLIST*, gTexlists_s_weaponl_board, 0x00AE7394, 2);

DataArray(NJS_TEXLIST*, gTexlists_scity_comobj, 0x0109E6E0, 17);
DataArray(NJS_TEXLIST*, gTexlists_scity_car, 0x010AD648, 17);
DataArray(NJS_TEXLIST*, gTexlists_scity_tjumpdai, 0x01092A20, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_truck, 0x01095084, 9);
DataArray(NJS_TEXLIST*, gTexlists_scity_hammer, 0x01093AD8, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_treest, 0x01091A28, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_lamp, 0x010A871C, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_misc, 0x010A9268, 8);
DataArray(NJS_TEXLIST*, gTexlists_scity_board, 0x01089470, 6);
DataArray(NJS_TEXLIST*, gTexlists_scity_signs, 0x0109F1C8, 25);
DataArray(NJS_TEXLIST*, gTexlists_scity_signboard, 0x010A7F50, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_poster, 0x010919F0, 3);
DataArray(NJS_TEXLIST*, gTexlists_scity_treestnb, 0x0109224C, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_treeback, 0x010944D4, 2);
DataArray(NJS_TEXLIST*, gTexlists_scity_trees, 0x010DF118, 6);
DataArray(NJS_TEXLIST*, gTexlists_scity_pickup, 0x01093528, 2);

DataArray(NJS_TEXLIST*, gTexlists_shcity_comobj, 0x0158D618, 16);
DataArray(NJS_TEXLIST*, gTexlists_shcity_hammer, 0x015740A8, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_hammer2, 0x0156D390, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_tjumpdai, 0x01572DC0, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_dobj, 0x0158529C, 4);
DataArray(NJS_TEXLIST*, gTexlists_shcity_robj, 0x01562A5C, 11);
DataArray(NJS_TEXLIST*, gTexlists_shcity_glight, 0x0156C170, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_airship, 0x01522574, 3);
DataArray(NJS_TEXLIST*, gTexlists_shcity_nights, 0x0156E4E8, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_roadblock, 0x0153D394, 3);
DataArray(NJS_TEXLIST*, gTexlists_shcity_rlight, 0x0157CA1C, 3);
DataArray(NJS_TEXLIST*, gTexlists_shcity_pole, 0x015773FC, 4);
DataArray(NJS_TEXLIST*, gTexlists_shcity_fun, 0x01573710, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_arrow, 0x01562FDC, 3);
DataArray(NJS_TEXLIST*, gTexlists_shcity_poster, 0x01572D80, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_shakelane, 0x01589C44, 3);
DataArray(NJS_TEXLIST*, gTexlists_shcity_roadblockrail, 0x0156C1B0, 2);
DataArray(NJS_TEXLIST*, gTexlists_shcity_pickup, 0x01572980, 2);

DataArray(NJS_TEXLIST*, gTexlists_hbase_comobj, 0x00A2D5E0, 14);
DataArray(NJS_TEXLIST*, gTexlists_hbase_contwood, 0x00ADC344, 5);
DataArray(NJS_TEXLIST*, gTexlists_hbase_contiron, 0x00ADB5F8, 5);
DataArray(NJS_TEXLIST*, gTexlists_hbase_solidbox, 0x00ADB2D8, 2);

#pragma endregion

#pragma region Individual Texture Lists

DataPointer(NJS_TEXLIST, texlist_efftex_common, 0x0104D80C);
DataPointer(NJS_TEXLIST, texlist_objtex_common, 0x0104DC2C);

DataPointer(NJS_TEXLIST, texlist_bane, 0x00B533C0);

DataPointer(NJS_TEXLIST, texlist_ring, 0x00B56360);
DataPointer(NJS_TEXLIST, texlist_maru_kage, 0x00B56374);
DataPointer(NJS_TEXLIST, texlist_ringsparkle, 0x00B562E8);

DataPointer(NJS_TEXLIST, texlist_kasoku, 0x00B43638);
DataPointer(NJS_TEXLIST, texlist_kasoku_panel, 0x00B4364C);

DataPointer(NJS_TEXLIST, texlist_bigjump, 0x00B357A0);
DataPointer(NJS_TEXLIST, texlist_bigjump_panel, 0x00B35780);

DataPointer(NJS_TEXLIST, texlist_ironball2, 0x00B3D100);

DataPointer(NJS_TEXLIST, texlist_switch, 0x00B16AA4);
DataPointer(NJS_TEXLIST, texlist_savepoint, 0x00B1ADF4);
DataPointer(NJS_TEXLIST, texlist_tsuchiyama, 0x00B47FC8);
DataPointer(NJS_TEXLIST, texlist_itemboxballoon, 0x00B19008);
DataPointer(NJS_TEXLIST, texlist_bomb, 0x00B5D590);
DataPointer(NJS_TEXLIST, texlist_lens, 0x00B4D8A8);

DataPointer(NJS_TEXLIST, texlist_shield, 0x0171A90C);

DataPointer(NJS_TEXLIST, texlist_bsplash, 0x00B09818);
DataPointer(NJS_TEXLIST, texlist_hamon, 0x00B0A54C);


#pragma region Stage Specific

DataPointer(NJS_TEXLIST, texlist_greenhill_toge, 0x010E67F8);
DataPointer(NJS_TEXLIST, texlist_objtex_stg31, 0x010EDDFC);

#pragma endregion

#pragma endregion

#pragma endregion

#pragma endregion

DataPointer(Void*, pDropRings, 0x1A5A28C);
DataPointer(Void*, pParticleFunc, 0x1A5A290);
DataPointer(Void*, pDisplayItemBoxItemFunc, 0x1A5A294);
DataPointer(Void*, pEmeraldPieceFunc, 0x1A5A298);
DataPointer(Void*, pEmeraldGetSignFunc, 0x1A5A29C);
DataPointer(Void*, pExpManExecFunc, 0x1A5A2A0);
DataPointer(Void*, pObjectSkullObjFunc, 0x1A5A2A4);
DataPointer(Void*, pWaterRippleFunc, 0x1A5A2A8);
DataPointer(Void*, pWeatherFunc, 0x1A5A2AC);
DataPointer(Void*, pWater, 0x01A5A2B0);
DataPointer(Void*, pSomethingFunc, 0x1A5A2B4);
DataPointer(Void*, pSomethingFuncB, 0x1A5A2B8);
DataPointer(Void*, pSomethingFuncC, 0x1A5A2C0);

DataPointer(Void*, pStgCreateEffMessage, 0x01DE4680);
DataPointer(Void*, pInitBlareSprite, 0x01DE4684);
DataPointer(Void*, pDrawBlareSprite, 0x01DE4688);
DataPointer(Void*, pFreeBlareSprite, 0x01DE468C);

#pragma region land

// Use a landtable with Ginja models.
DataPointer(Bool, boolLandTableGinja, 0x01A5A2D8);

DataPointer(task*, LandManagerTp, 0x01945A04);

#pragma endregion

#pragma endregion

#endif // !SA2MODLOADER_VARIABLES_H
