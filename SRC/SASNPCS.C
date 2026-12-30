/***************************************************************************
 *                                                                         *
 *   SASNPCS.C                                                             *
 *                                                                         *
 *   The tables of the characters the game itself plays: their kinds,      *
 *   attacks, small talk and the groups they come in.                      *
 *                                                                         *
 **************************************************************************/

#include "gcomm.h"
#include "majorbbs.h"
#include "logsas.h"
#include "sas.h"

struct npctype npctypes[52] = {
  {"Droth","",0,0,0,3,1,1,1,{0},18,3,1,0,0,0,0,20,1,{1,1,1,
    1,1},0,0,0,{100,100},{{54},{121}},100,{73},0,{0},0,0,0,0,0,0,0,
    0,0,54,0,NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"Stu","",0,0,0,2,1,1,1,{0},18,3,1,0,0,0,0,20,0,{1,1,1,1,
    1},0,0,0,{0},{{0}},100,{73},0,{0},0,0,0,0,0,0,0,0,2,0,0,
    NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"Earl","",0,0,0,2,1,1,1,{0},8,3,1,0,0,0,0,20,0,{1,1,1,1,
    1},0,0,0,{0},{{0}},100,{74},0,{0},0,0,0,0,0,0,0,0,3,0,0,
    NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"innkeeper","",0,0,0,4,1,1,1,{0},15,3,1,0,0,0,0,0,2,{0},0,0,0,{0},{{0}},100,
    {79},0,{0},0,0,0,0,0,0,0,0,0,0,0,NTF_CORPSE},
  {"blacksmith","",0,0,0,2,1,2,1,{0},18,3,1,0,0,0,0,20,3,{1,1,1,
    1,1},0,0,0,{100},{{108}},100,{79},0,{0},0,0,0,0,0,0,0,0,0,0,0,
    NTF_DOORS|NTF_CORPSE},
  {"bartender","",0,0,0,2,1,1,1,{0},8,3,1,0,0,0,0,20,0,{1,1,1,
    1,1},0,0,0,{0},{{0}},100,{74},0,{0},0,0,0,0,0,0,0,0,1,0,0,
    NTF_DOORS|NTF_CORPSE},
  {"tailor","",0,0,0,3,1,5,1,{0},12,3,1,0,0,0,0,20,0,{1,1,1,
    1,1},0,0,0,{100},{{111}},100,{72},0,{0},0,0,0,0,0,0,0,0,7,0,0,
    NTF_DOORS|NTF_CORPSE},
  {"Hito","",0,0,0,3,1,1,1,{0},9,3,1,0,0,0,0,20,0,{1,1,1,1,
    1},0,0,0,{0},{{0}},0,{0},0,{0},0,0,0,0,0,0,0,0,5,0,0,
    NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"Vern","",0,0,0,2,1,1,1,{0},5,3,1,0,0,0,0,10,0,{1,1,1,1,
    1},0,0,0,{0},{{0}},100,{73},0,{0},0,0,0,0,0,0,0,0,4,0,0,
    NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"Gleb","",0,0,0,2,1,3,2,{0},11,3,1,0,0,0,0,20,0,{1,1,1,1,
    1},0,0,0,{0},{{0}},100,{73},100,{71},0,0,0,0,0,0,0,0,6,0,0,
    NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"sheriff","",0,0,0,2,1,1,1,{0},20,3,2,0,0,0,0,80,0,{1,1,1,
    1,1},0,0,0,{100},{{107}},100,{78},0,{0},0,0,0,0,0,0,0,0,0,0,0,
    NTF_DOORS|NTF_CORPSE},
  {"priest","priests",0,0,0,2,1,1,3,{0},12,3,1,0,0,0,0,30,0,{1,1,
    1,1,1},0,0,0,{0},{{0}},0,{0},100,{71},0,0,0,0,0,0,0,0,0,0,
    0,NTF_DOORS|NTF_CORPSE},
  {"Liz","",0,0,0,1,2,1,1,{0},14,3,1,0,0,0,0,90,0,{1,1,1,1,
    1},0,0,0,{100},{{126}},100,{74},0,{0},0,0,0,0,0,0,0,0,0,0,0,
    NTF_NAMED|NTF_DOORS|NTF_CORPSE},
  {"anhkheg","anhkhegs",NDANHK,0,1,-1,0,0,0,{0},3,1,1,100,80,30,16,70,0,{0},0,0,
    0,{0},{{0}},0,{0},0,{0},0,45,3,8,0,0,4,800,0,0,0,NTF_CORPSE},
  {"giant ant","giant ants",0,0,1,-1,0,0,0,{0},2,1,1,0,0,0,17,90,0,{0},0,0,0,
    {0},{{0}},0,{0},0,{0},0,40,3,3,0,0,2,40,0,0,0,NTF_CORPSE},
  {"badger","badgers",0,0,1,-1,0,0,0,{0},2,2,3,70,0,0,15,70,0,{0},10,5,0,{0},
    {{0}},0,{0},0,{0},86,35,2,2,2,2,2,30,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"basilisk","basilisks",NDBASI,0,2,-1,0,0,0,{0},6,1,1,100,90,1,18,40,0,{0},60,
    5,0,{0},{{0}},0,{0},0,{0},86,35,6,6,1,1,4,1000,0,0,0,NTF_CORPSE},
  {"giant [bat]","giant [bats]",0,0,2,-1,0,0,0,{0},1,2,1,0,0,0,20,100,4,{0},0,0,
    0,{0},{{0}},0,{0},0,{0},0,10,0,0,1,4,2,5,0,0,0,NTF_CORPSE},
  {"giant [beetle]","giant [beetles]",0,0,1,-1,0,0,0,{0},5,1,1,0,0,0,21,80,0,
    {0},0,0,0,{0},{{0}},0,{0},0,{0},0,40,5,5,0,0,4,240,0,0,0,NTF_CORPSE},
  {"beholder","beholders",NDBEHO,0,3,-1,0,0,0,{0},9,1,1,100,0,0,19,40,0,{0},60,
    5,0,{0},{{0}},0,{0},0,{0},0,50,6,10,0,0,4,150,0,0,0,NTF_CORPSE},
  {"black [bear]","black [bears]",0,0,2,-1,0,0,0,{0},3,2,3,60,30,1,2,20,0,{0},0,
    0,0,{0},{{0}},0,{0},0,{0},87,20,3,3,3,3,3,500,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"boar","boars",0,0,2,-1,0,0,0,{0},3,3,1,0,0,0,22,80,0,{0},0,0,0,{0},{{0}},0,
    {0},0,{0},86,20,3,3,3,3,3,150,0,0,0,NTF_CORPSE},
  {"brown [bear]","brown [bears]",0,0,2,-1,0,0,0,{0},3,2,3,60,30,1,9,20,0,{0},0,
    0,0,{0},{{0}},0,{0},0,{0},87,25,5,5,5,5,4,500,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"giant [centipede]","giant [centipedes]",0,0,2,-1,0,0,0,{0},1,1,1,0,0,0,23,
    100,0,{0},90,3,0,{0},{{0}},0,{0},0,{0},0,5,0,0,2,2,4,40,0,0,0,NTF_CORPSE},
  {"crocodile","crocodiles",0,0,2,-1,0,0,0,{0},3,3,1,0,0,0,11,10,0,{0},40,5,0,
    {0},{{0}},0,{0},0,{0},86,30,3,3,0,0,4,250,0,0,0,
    NTF_INWATER|NTF_CORPSE|NTF_EATSDEAD},
  {"cyclops","cyclops'",NDCYCL,0,2,-1,0,0,0,{0},5,3,1,0,0,0,24,40,0,{0},20,4,0,
    {100},{{97,92}},0,{0},0,{0},0,40,5,5,0,0,4,350,0,0,0,
    NTF_GREEDY|NTF_CORPSE},
  {"dog","dogs",NDDOG,0,0,3,0,0,0,{0},2,3,1,0,0,0,1,40,5,{0},90,1,0,{0},{{0}},0,
    {0},0,{0},0,20,1,1,1,1,2,40,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"dragon","dragons",NDRDRAG,0,3,-1,0,0,0,{0},10,2,3,60,80,5,25,40,0,{0},0,0,0,
    {0},{{0}},0,{0},0,{0},88,80,9,11,0,0,5,2000,0,0,0,
    NTF_FIREPROOF|NTF_TRACKS|NTF_CORPSE},
  {"ettin","ettins",NDETTIN,0,3,-1,0,0,0,{0},10,3,1,0,0,0,26,80,0,{0},10,4,0,
    {100},{{98,97}},50,{87},0,{0},0,40,10,10,0,0,5,520,0,0,0,
    NTF_GREEDY|NTF_CORPSE},
  {"gargoyle","gargoyles",NDGARG,0,3,-1,0,0,0,{0},5,2,2,0,0,0,27,60,0,{0},10,4,
    1,{0},{{0}},0,{0},0,{0},86,30,4,4,4,4,3,150,0,0,0,NTF_GREEDY|NTF_CORPSE},
  {"ghast","ghasts",0,0,3,-1,0,0,-1,{0},4,2,3,80,0,0,7,80,0,{0},0,0,0,{0},{{0}},
    0,{0},0,{0},0,35,4,4,0,0,3,120,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_TRACKS|NTF_CORPSE|NTF_EATSDEAD},
  {"ghoul","ghouls",0,0,3,-1,0,0,-1,{0},1,1,3,80,0,0,6,80,0,{0},0,0,0,{0},{{0}},
    0,{0},0,{0},0,25,2,2,0,0,3,120,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_TRACKS|NTF_CORPSE|NTF_EATSDEAD},
  {"gnoll","gnolls",NDGNOLL,0,3,-1,0,0,0,{0},2,2,1,0,0,0,28,60,0,{0},70,2,0,
    {100,80},{{93,103,114,107,127},{91,89,89,90}},100,{73,79,77},0,{0},0,30,2,
    2,0,0,4,200,0,0,0,NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"goblin","goblins",NDGOBLIN,0,3,-1,0,0,0,{0},1,1,1,0,0,0,0,60,0,{0},70,2,0,
    {100,80},{{118,120,114},{91,89,89,90}},100,{73,74,75},0,{0},0,25,1,1,0,0,
    2,45,0,0,0,NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"stone [golem]","stone [golems]",NDSGOLEM,0,2,-1,0,0,0,{0},8,1,1,0,0,0,29,20,
    0,{0},0,0,0,{0},{{0}},0,{0},0,{0},0,30,0,0,60,60,4,900,0,0,0,
    NTF_GREEDY|NTF_DOORS},
  {"griffon","griffons",NDGRIFF,0,1,-1,0,0,0,{0},7,2,3,80,0,0,30,40,0,{0},10,4,
    0,{0},{{0}},0,{0},0,{0},86,40,7,7,0,0,4,250,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"hell [hound]","hell [hounds]",NDHELLH,0,3,-1,0,0,0,{0},7,2,1,60,0,3,31,80,0,
    {0},10,4,0,{0},{{0}},0,{0},0,{0},86,35,4,7,0,0,3,60,0,0,0,
    NTF_TRACKS|NTF_CORPSE},
  {"hobgoblin","hobgoblins",NDHOBGOB,0,3,-1,0,0,0,{0},2,2,1,0,0,0,0,60,0,{0},40,
    2,0,{100,80},{{118,120,114,124,126},{91,89,89,90}},100,{73,74,75},0,{0},0,
    30,1,1,1,1,3,180,0,0,0,NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"jackal","jackals",NDJACKAL,0,1,-1,0,0,0,{0},1,2,1,0,0,0,1,80,0,{0},80,2,0,
    {0},{{0}},0,{0},0,{0},86,20,0,0,1,4,2,20,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"kobold","kobolds",0,0,3,-1,0,0,0,{0},1,1,1,0,0,0,0,60,0,{0},50,2,0,{100,80},
    {{109,103,118,110,120},{89,89,89,90}},100,{73,79,74},0,{0},0,20,0,0,1,4,2,
    60,0,0,0,NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"lich","liches",NDLICH,0,3,-1,0,0,-1,{0},12,1,1,0,0,0,0,30,0,{0},0,0,1,{0},
    {{0}},0,{0},100,{70},0,70,11,15,0,0,3,80,0,0,0,NTF_GREEDY|NTF_DOORS},
  {"minotaur","minotaurs",NDMINO,0,3,-1,0,0,0,{0},7,2,1,0,0,0,33,70,0,{0},0,0,0,
    {0},{{0}},0,{0},0,{0},0,25,6,6,3,3,4,325,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_TRACKS|NTF_CORPSE},
  {"night [hag]","night [hags]",NDNHAG,0,3,-1,0,0,0,{0},8,1,1,0,0,0,33,40,0,{0},
    20,4,3,{0},{{0}},0,{0},100,{70},0,5,8,8,0,0,3,100,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"orc","orcs",0,0,3,-1,0,0,0,{0},1,2,1,0,0,0,0,80,0,{0},70,2,0,{100,80},{{93,
    103,118,120},{89,89,89,90}},100,{73,79,74},0,{0},0,25,1,1,0,0,3,160,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"shark","sharks",0,0,2,-1,0,0,-2,{0},3,2,1,0,0,0,3,100,0,{0},40,3,0,{0},
    {{0}},0,{0},0,{0},0,30,5,5,0,0,4,1000,0,0,0,
    NTF_SWIMS|NTF_TRACKS|NTF_CORPSE|NTF_EATSDEAD},
  {"skeleton","skeletons",0,0,2,-1,0,0,-1,{0},1,1,1,0,0,0,4,80,0,{0},0,0,0,{50},
    {{119,117}},0,{0},0,{0},0,20,1,1,0,0,3,20,0,0,0,NTF_GREEDY|NTF_DOORS},
  {"troll","trolls",0,0,3,-1,0,0,0,{0},6,2,3,80,0,0,10,80,0,{0},0,0,0,{0},{{0}},
    0,{0},0,{0},0,35,6,6,6,6,4,220,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_TRACKS|NTF_CORPSE},
  {"wolf","wolves",0,0,2,-1,0,0,0,{0},3,3,1,0,0,0,13,80,0,{0},20,5,0,{0},{{0}},
    0,{0},0,{0},86,25,3,3,3,3,3,50,0,0,0,NTF_TRACKS|NTF_CORPSE|NTF_EATSDEAD},
  {"wolverine","wolverines",0,0,1,-1,0,0,0,{0},3,2,3,60,0,0,14,80,0,{0},10,5,0,
    {0},{{0}},0,{0},0,{0},86,30,3,3,0,0,2,30,0,0,0,NTF_TRACKS|NTF_CORPSE},
  {"wyvern","wyverns",0,0,3,-1,0,0,0,{0},8,2,2,80,40,5,8,80,6,{0},0,0,0,{0},
    {{0}},0,{0},0,{0},86,40,7,7,7,7,4,750,0,0,0,
    NTF_FIREPROOF|NTF_TRACKS|NTF_CORPSE},
  {"yeti","yeti",0,0,1,-1,0,0,0,{0},5,4,2,75,0,0,12,80,0,{0},25,4,0,{0},{{0}},0,
    {0},0,{0},0,35,6,6,0,0,4,350,0,0,0,NTF_GREEDY|NTF_DOORS|NTF_CORPSE},
  {"zombie","zombies",0,0,2,-1,0,0,-1,{0},2,1,2,100,0,0,5,80,0,{0},0,0,0,{0},
    {{0}},0,{0},0,{0},0,10,2,2,0,0,3,140,0,0,0,
    NTF_GREEDY|NTF_DOORS|NTF_CORPSE}
};
struct attack attacks[35] = {
  {{0}},
  {{ATK001},{MIS001A},{1},{4}},
  {{ATK004,ATK004,ATK005,0,0,ATK006},{MIS004,MIS004,MIS005},{1,1,1,0,0,2},{3,3,
    6,0,0,8},{1,0,1,0,2},{0,0,0,0,0,ATF_STUN},{0,0,0,0,0,0,0,1}},
  {{ATK011},{MIS011},{3},{12},{2}},
  {{ATK003},{MIS003},{1},{4}},
  {{ATK008,ATK002},{MIS008,MIS002},{1,1},{8,8},{0},{ATF_DISEASE,ATF_DISEASE},{0,
    1}},
  {{ATK009,ATK009,ATK010},{MIS009,MIS009,MIS010},{1,1,1},{3,3,6},{0},
    {ATF_PARALYZE,ATF_PARALYZE},{0,0,0,1}},
  {{ATK009,ATK009,ATK010},{MIS009,MIS009,MIS010},{1,1,1},{4,4,8},{0},
    {ATF_PARALYZE2,ATF_PARALYZE2},{0,0,0,1}},
  {{ATK001,ATK012,0,0,0,ATK019},{MIS001,MIS012,0,0,0,MIS019},{2,1},{16,6},{0},
    {0,ATF_POISON,0,0,0,ATF_BURN|ATF_ONLYFAR|ATF_SURE},{1}},
  {{ATK004,ATK004,ATK005,0,0,ATK006},{MIS004,MIS004,MIS005,0,0,MIS006},{1,1,1,0,
    0,2},{6,6,8,0,0,12},{0},{0,0,0,0,0,ATF_STUN},{0,0,0,0,0,0,0,1}},
  {{ATK009,ATK009,ATK001},{MIS009,MIS009,MIS001},{5,5,2},{8,8,12}},
  {{ATK002},{MIS002},{1},{12}},
  {{ATK009,ATK009},{MIS009,MIS009},{3,3},{18,18}},
  {{ATK005},{MIS005},{2},{8}},
  {{ATK009,ATK009,ATK005},{MIS009,MIS009,MIS005},{1,1,2},{4,4,5}},
  {{ATK009,ATK009,ATK005},{MIS009,MIS009,MIS005},{1,1,1},{2,2,3}},
  {{ATK016,0,0,0,0,ATK013},{MIS016,0,0,0,0,MIS013},{3,0,0,0,0,8},{18,0,0,0,0,
    32},{0},{0,0,0,0,0,ATF_FAR}},
  {{ATK007},{MIS007},{2},{8},{0},{ATF_POISON},{2}},
  {{ATK011,0,0,0,0,ATK014},{MIS011,0,0,0,0,MIS014},{1},{10},{0},{0,0,0,0,0,
    ATF_FAR|ATF_PETRIFY},{0,0,0,0,0,0,0,0,0,0,0,0,1}},
  {{ATK015,ATK015,ATK015},{MIS015,MIS015,MIS015},{4,4,4},{16,16,16},{0},
    {ATF_FAR,ATF_FAR|ATF_PETRIFY,ATF_FAR|ATF_KILL},{0,0,0,0,0,0,0,0,0,0,0,1,
    2}},
  {{ATK001},{MIS001},{1},{3}},
  {{ATK016},{MIS016},{5},{20}},
  {{ATK017},{MIS017},{3},{12}},
  {{ATK001},{MIS001},{0},{0},{0},{ATF_POISON},{3}},
  {{ATK018},{MIS018},{3},{6}},
  {{ATK009,ATK009,ATK011,0,0,ATK019},{MIS009,MIS009,MIS011,0,0,MIS019},{1,1,3},
    {8,8,30},{0},{0,0,0,0,0,ATF_BURN|ATF_ONLYFAR|ATF_SURE}},
  {{ATK018},{MIS018},{3},{16}},
  {{ATK009,ATK009,ATK010},{MIS009,MIS009,MIS010},{1,1,1},{3,3,6}},
  {{ATK008},{MIS008},{2},{8}},
  {{ATK018},{MIS018},{3},{24}},
  {{ATK020,ATK020,ATK021},{MIS020,MIS020,MIS021},{1,1,2},{4,4,16}},
  {{ATK001,0,0,0,0,ATK019},{MIS001,0,0,0,0,MIS019},{1},{10},{0},{0,0,0,0,0,
    ATF_BURN|ATF_ONLYFAR|ATF_SURE}},
  {{ATK022},{MIS022},{1},{10},{0},{ATF_PARALYZE},{0,0,0,1}},
  {{ATK002,ATK023},{MIS002,MIS023},{1,2},{4,8}},
  {{ATK008},{MIS008},{2},{12}}
};
struct atkfx poisonfx[4] = {
  {0},
  {100,3,0,0,{4,6}},
  {100,0,0,0,{2,4}},
  {100,0,0,0,{1,2}}
};
struct atkfx diseasefx[2] = {
  {0},
  {5,25,0,0,{1,3}}
};
struct atkfx cursefx[2] = {
  {0},
  {0}
};
struct atkfx paralysisfx[2] = {
  {0},
  {100,0,2,3}
};
struct atkfx sleepfx[2] = {
  {0},
  {0}
};
struct atkfx weakfx[2] = {
  {0},
  {0}
};
struct atkfx unconsciousfx[2] = {
  {0},
  {0}
};
struct atkfx stunfx[2] = {
  {0},
  {30,0,3,5}
};
struct atkfx blindfx[2] = {
  {0},
  {0}
};
struct atkfx deaffx[2] = {
  {0},
  {0}
};
struct atkfx drunkfx[2] = {
  {0},
  {0}
};
struct atkfx deathfx[2] = {
  {0},
  {20}
};
struct atkfx stonefx[3] = {
  {0},
  {100},
  {30}
};
struct atkfx freezefx[2] = {
  {0},
  {0}
};
struct atkfx eradicatefx[2] = {
  {0},
  {0}
};
int fxspare[20] = {0};
struct chatter chatters[7] = {
  {0},
  {20,{ANC00101,-3,ANC00102,-3,ANC00103},{0},{0},{0},{CHF_SHOUT,0,CHF_SHOUT,0,
    CHF_SHOUT}},
  {10,{ANC00201,ANC00202,ANC00203,ANC00201,ANC00202,ANC00203},{NOISE002,
    NOISE002,NOISE002,NOISE002,NOISE002,NOISE002},{0},{9,9,9,9,9,9},
    {CHF_EMOTE,CHF_EMOTE,CHF_EMOTE,CHF_EMOTE,CHF_EMOTE,CHF_EMOTE},1},
  {40,{0},{NOISE001},{0},{18}},
  {40,{0},{NOISE005},{0},{18}},
  {20,{ANC00301,ANC00302,ANC00303,0,ANC00304},{NOISE003,0,NOISE003},{0},{18,0,
    18},{CHF_EMOTE,CHF_EMOTE,CHF_EMOTE,0,CHF_EMOTE}},
  {20,{0},{NOISE004},{0},{18}}
};
struct npcgroup grouptbl[13] = {
  {1,1,0,0,0,98,31,0,96,99,28,32,0,0,{0},720,NGF_ATSTART},
  {2,1,0,0,0,101,41,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {3,1,0,0,0,95,49,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {4,1,0,0,0,88,39,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {5,1,0,0,0,110,33,0,0,0,0,0,0,0,{50},720,NGF_ATSTART},
  {6,1,0,0,0,94,42,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {7,1,0,0,0,90,48,0,0,0,0,0,0,0,{46},720,NGF_ATSTART},
  {8,1,0,0,0,100,49,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {9,1,0,0,0,108,42,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {10,1,0,0,0,114,40,0,0,0,0,0,0,0,{36},720,NGF_ATSTART},
  {11,1,0,0,0,105,44,0,89,114,32,50,0,0,{0},720,NGF_ATSTART},
  {12,1,0,0,0,60,43,0,0,0,0,0,0,0,{66,68},720,NGF_ATSTART},
  {13,1,0,0,0,92,45,0,87,114,28,50,0,0,{0},720,NGF_ATSTART}
};

/*
Keeps the linker from leaving this file out.
Original address: 9:0000.
*/
void sasnpcs(void)
{
}

/*
Number of kinds of characters.
Original address: 9:0008.
*/
int numnpct(void)
{
    return(sizeof(npctypes)/sizeof(struct npctype));
}

/*
Number of groups of characters.
Original address: 9:0013.
*/
int numgrpt(void)
{
    return(sizeof(grouptbl)/sizeof(struct npcgroup));
}

/*
Finds a kind of character by its name or its plural; with whole at 0 the
name must be complete, else its beginning is enough.  Returns the number
of the kind from 1, or 0.
Original address: 9:001E.
*/
int find_npc_type(char *name,int whole)
{
    struct npctype *type;
    int i;

    parsenoun(name);
    for (i=0,type=npctypes;numnpct()>i;i++,type++) {
        if (whole) {
            if (beginswith(nounbuf,type->name) || beginswith(nounbuf,type->plural)) {
                return(i+1);
            }
        } else if (samename(nounbuf,type->name) || samename(nounbuf,type->plural)) {
            return(i+1);
        }
    }
    return(0);
}
