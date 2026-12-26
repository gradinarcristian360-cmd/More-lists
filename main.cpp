#include <Geode/Geode.hpp>
#include <Geode/modify/CCScheduler.hpp>
#include <Geode/ui/ScrollLayer.hpp>
#include <Geode/utils/web.hpp>
#include <Geode/utils/async.hpp>
#include <Geode/utils/general.hpp>

using namespace geode::prelude;

// url: ranked list from a website. query/demon: GD server search (not a ranking)
struct List { const char* name; const char* url; const char* query; int demon; };

static const List LISTS[] = {
    {"Easy Demon List", "https://easydemonlist.pages.dev/data/_list.json", "", 0},
    {"Medium Demon List", "https://mediumdemonslist.pages.dev/data/_list.json", "", 0},
    {"Hard Demon List", "https://hdl.pages.dev/data/_list.json", "", 0},
    {"Unrated Demons List", "https://udl.pages.dev/data/_list.json", "", 0},
    {"The Shitty List", "https://tsl.pages.dev/data/_list.json", "", 0},
    {"Insane Demon List", "https://insanedemonlist.com/api/levels", "", 0},
    {"Platformer List", "https://pemonlist.com/api/list?limit=150", "", 0},
    {"Challenge List", "https://challengelist.gd/api/v1/demons/?limit=100", "", 0},
    {"Nine Circles List", nullptr, "", -2},
    {"Impossible Levels List", "https://api.impossiblelevels.com/api/Levels/details", "", 0},
    {"Physically Impossible", nullptr, "", -1},
    {"2 Player List", "https://2plist.github.io/2plist/data/_list.json", "", 0},
    {"Future Demons", nullptr, "future demons", 0},
    {"Upcoming", nullptr, "upcoming", 0},
    {"Wave Challenge", nullptr, "wave challenge", 0},
    {"Ship Challenge", nullptr, "ship challenge", 0},
    {"Ball Challenge", nullptr, "ball challenge", 0},
    {"UFO Challenge", nullptr, "ufo challenge", 0},
    {"Spider Challenge", nullptr, "spider challenge", 0},
    {"Swing Challenge", nullptr, "swing challenge", 0},
    {"Robot Challenge", nullptr, "robot challenge", 0},
    {"Timings", nullptr, "timings", 0},
    {"Spam Challenge List", nullptr, "", -3},
    {"Cube Challenge List", nullptr, "", -4},
    {"Memory", nullptr, "memory", 0},
    {"Nerve Control", nullptr, "nerve control", 0},
    {"Underrated", nullptr, "underrated", 0},
    {"Hardest Coins", nullptr, "hardest coins", 0},
    {"Platformer Challenge", nullptr, "platformer challenge", 0},
    {"Silent Levels List", "https://api.impossiblelevels.com/api/Levels/details?listType=SLL", "", 0},
};

struct Level { std::string name; std::string creator; int id; Ref<GJGameLevel> info = nullptr; std::string slug = {}; };

// Physically Impossible list (PILL), ranks 1-150, from an unofficial transcription
static const char* PILL = R"LIST(
#1 Paired Dream,117460059
#2 Violet Desdending,115015297
#3 cant let go,114131677
#4 iab never clear,109313290
#5 TimeIS,117327737
#6 Celestial,113802098
#7 emptiness,105979418
#8 The Disturbed,113216902
#9 The Beyond,72857905
#10 exptiness,105979694
#11 Vevendy,105979904
#12 The Omega,76852429
#13 yo soy mate,106035926
#14 alone,113216913
#15 Idk Level,114864277
#16 PILLLife,105980866
#17 Vexation,92586133
#18 momiji inubashiri,105981559
#19 SilentLess v2,112724474
#20 SilentLess,112724468
#21 My little wal,118411199
#22 The Void,71736032
#23 endlessness,79678733
#24 a generic pill level,105982461
#25 The End,71712801
#26 PILLife Challenge,0
#27 CCLocalLevels,113086872
#28 pain,90733710
#29 guy im can spam,84897355
#30 tine machvine,110291730
#31 Matrix Nightmare,28110330
#32 Revenge of Satan,26470162
#33 Minus World IV,25172123
#34 Brutal Hell,113087685
#35 Minus World II,24364859
#36 Final Hell III,21654730
#37 Emptyness Challenge,82393774
#38 The Wall,13419751
#39 Saranghae,92686197
#40 discomfort,95993828
#41 Mishiranu,92296431
#42 The human limit,83115392
#43 Amorgos On Track,78881999
#44 TACO Legend,111671628
#45 The Golden,83095254
#46 Reaktor Symphony,59404996
#47 Silent Cant Let Go,111671815
#48 BLUE EYES,91987194
#49 mindblowing,95073866
#50 QUATRE,75839011
#51 Let The Light In,116393856
#52 Grim Legend III,109238515
#53 IM GAY,106004071
#54 Bloodbath II,35717743
#55 Deimos wrath,115476120
#56 Blast PILLcessing,106737802
#57 TrES 2b Pt1,95901710
#58 The Hell Fart,82658727
#59 PLUSfinale,89992836
#60 STRANGE LOVE STALK,111571677
#61 Ageratin Altissima,33029431
#62 CUBBY IS ON THE PILL,113124103
#63 Grimmicination,111019240
#64 LOWEFFORTLEVEL,112491522
#65 Atom,95035379
#66 Sakupen Balls,113217681
#67 XYXS,111980161
#68 mold,117770114
#69 Darkest Matter,88638164
#70 Theory of Amorgos 2,81982570
#71 Nightmare Clubstep,17247003
#72 Antares,83064361
#73 Mistakes,93216830
#74 theory of CVOLTON,13236287
#75 Mirror Caslte v2,114113921
#76 Theory of PILL,83122391
#77 The Beyond,113124304
#78 Aminematue,82676749
#79 1 point sigma,113594707
#80 grim ship trials,112292496
#81 bleed,115872992
#82 pill spam,117735554
#83 PILLTouch,93174150
#84 ZdeadlysatanXv10yPI,117770411
#85 decodemotharfockars,81115375
#86 OnePointZeroChamber,116190545
#87 The Purple Cave,16385249
#88 PHYSICALLY IMPOSSIBL,72411752
#89 PROBABLYFINNANEVERCL,87432622
#90 Silent Matter v2,114076505
#91 Arctic Legends,82417385
#92 satanic circles,13982108
#93 Cyan Midnight,81032866
#94 TONE ALLEY,83232887
#95 I Love You,113751224
#96 True Begining,77617644
#97 NEUROGENESIS,79100909
#98 Silent Density,114382404
#99 Aerodynamix,116159450
#100 PLUSworld,105983321
#101 slit throat,92435006
#102 Cetified Circles,115879384
#103 Silent Kingdom,114382486
#104 Ego death,93987349
#105 cursed never verify,82697010
#106 Hexagon Force,111671954
#107 MindOnYou,115883966
#108 clubstep copyable 2,110626590
#109 i n t r o,113751224
#110 Silent Ballistic Cyc,82617471
#111 CHANGED,89042163
#112 Green,111571654
#113 LOVE HATE,90368597
#114 CANONICAL PATH,115471873
#115 Ultra Silent Circles,17217404
#116 SUPERUCLLCHAMBER,98160918
#117 Triton,88549128
#118 flight of pi,113423619
#119 no homo,82359755
#120 DXXXIXCXXI,111571655
#121 LA DASHERS KICK,115711094
#122 lol wut,83719155
#123 Barnard 68,93529734
#124 Deadly Silent Ego,36002368
#125 Bloodied Journey,17217360
#126 supreme Machine,17127458
#127 Silent Death,25342942
#128 Mirror castle,114383073
#129 Fingerdash Copyable,110633278
#130 Silent Faith,114383161
#131 I do dat,110985332
#132 ZEPHYR,88766977
#133 Chalserus,83667551
#134 Silent lunar,114383196
#135 TON 618,81363568
#136 ultra votation,75910362
#137 TrES 2b OG,80614860
#138 Best of Hell,21341147
#139 Venom Legend,20171899
#140 Silent KataTARTARUS,62632719
#141 Tartaress,72433761
#142 My Dream,104546051
#143 Factory of death,111767848
#144 ICE KINGDOM,43790518
#145 TrES 2b Pt2,96571309
#146 Think fast,961623
#147 ICE LEGEND,21797278
#148 Silent Bloodbath,14514286
#149 hadal zone,60827844
#150 2 0 2 3,115305873
)LIST";

// Nine Circles Demonlist top 150: name|creator,ID (0 = search GD by name)
static const char* NINE = R"LIST(
#1 Antarctic Lights|declanlc & more,144988390
#2 Subsuming Vortex|SeptaGon7 & Renn241,0
#3 Ultra Paracosm (Declanlc)|declanlc & Renn241,0
#4 Defeated Circles|GXQ & more,0
#5 Sakupen Circles|Muffy450 & more,0
#6 Fracture|ArrowGazi & Dezstro,0
#7 Solar Flare|Linear2 & Rynoxious,0
#8 The Hallucination|SyQual & VoTcHi,0
#9 Sonic Wave Infinity|APTeamOfficial,0
#10 Aerial Gleam|EndLevel & more,0
#11 Crackhead Circles|AlrexX,0
#12 Ringy Paracosm|GDNachoo,0
#13 Indivine|Mercury6779 & more,0
#14 Axiom Asterism|Filqh,0
#15 Rigel|Dan2D,0
#16 Cosmic Cyclone|APTeamOfficial,0
#17 Deep Bass|Wespdx & Spectruh,0
#18 Arctic Lights|EndLevel & iIiViRuZiIi,0
#19 Aquatic Auroras|EndLevel, El3ctr0 & LimeTime313,0
#20 the DEADLANDS|handsomeorange,0
#21 Hyper Paracosm|iIiViRuZiIi & ItzMika,0
#22 Golden Flare|krakow1918,0
#23 Sonic Wave Rebirth|Serponge & FunnyGame,0
#24 Sonic Wave|Cyclic,0
#25 Molten Core|Janucha,0
#26 Generic Wave|Pennutoh & Enlex,0
#27 Friday Vortex|Cersia, declan & GrenadeofTacos,0
#28 FIREPOWER|Sillow,0
#29 Biohazard|Mattsstuff,0
#30 Bete Noire|Phantom7Ks & more,0
#31 Bausha Vortex|Pennutoh,0
#32 Balengu Vortex|Temp, ItsHybrid & HJfod,0
#33 VALOVI|Failcat,0
#34 I Cry|GrenadeofTacos,0
#35 Hyper Paradox|ItsHybrid & more,0
#36 ABEL|DienID,0
#37 Auditory Breaker|LazerBlitz & Manix648,0
#38 Mujigae|TheShadowRealm,0
#39 Abandoned Planet|Metalface221,0
#40 Hateful Reflection|GD Iris, Skrypto & Yoonsr,0
#41 Infinite Inversion|Filqh,0
#42 Putrefaction|Fawxu & Shmigels,0
#43 Poltergeist Reborn|Pennutoh,0
#44 Astrophobia|Jakalope, royen & Valentine,0
#45 Tenth Circle|DeniPol & NormDanchik,0
#46 Azurite|royen,0
#47 Down Bass|Spectruh,0
#48 Cat Planet|IcEDCave,0
#49 Convulsing Light|Yerylik,0
#50 cerebral hemorrhage|NateFH,0
#51 Our Fountain|LP44,0
#52 Project alter|soumpeixe,0
#53 Nove Cerchi|LudiumGD,0
#54 In Circles|Somie,0
#55 Bisharp Minor|Fawxu,0
#56 Redemption|ZestWagon,0
#57 Tung Tung Sahurcles|ArraegenGD,0
#58 Bangarang|LP44,0
#59 No Survivors|Fawxu,0
#60 Nine CircleX|ViPriN, Rustam & Zobros,0
#61 Cant Let Go Circles|awesomeme360,0
#62 Time Lapse|GrenadeofTacos,0
#63 Falling Stars|nyseoul,0
#64 infinite circles v2|GMDomy,0
#65 IMPULSE|jbooster,0
#66 The Mines Circles|royen & more,0
#67 Undergound|Metalface221,0
#68 Crimson Clutter|RedUniverse,0
#69 hallucinate|vayulena,0
#70 Psychedelic Circles|spuddles,0
#71 Neliswave|MaFFaKa & MinAY,0
#72 Future Circles|KeiAs,0
#73 Sinister Glow|cherryteam,0
#74 In Cargill|LP44,0
#75 Apollo 13|Metalface221,0
#76 Planet Circles|Liccho & xSolar,0
#77 Catastrophic|Lalter,0
#78 Flat Major|TigerXero & Metalface221,0
#79 The Secret Box|Metalface221,0
#80 Rubenia|TeamNPC,0
#81 Purgatory|Bonsow,0
#82 pulsar|iIAkariIi & Shiryuu7,0
#83 FaifBass|NucleusCore34 & WhoIsManiu,0
#84 Sonic Wave Unlimited|APTbutAwesome,0
#85 Antique Circles|LmAnubis,0
#86 Power|ToxYc & Alvaromg15,0
#87 After Image|ColinT,0
#88 Through the Aether|BibbyDib111,0
#89 Heritage|Karma8,0
#90 Zacarias|BrazilTeam,0
#91 Nine Paws|MaxyLAND & More,0
#92 Frozen Jawbreaker|ItzMika & Salvador,0
#93 Carp Minor|fishbass,0
#94 Super Mario Wave|Toma36,0
#95 Sine Wavs|Dorami,0
#96 Terraphobia|Jakalope,0
#97 The RealistiK|SeveranceD,0
#98 Fishbass|fishbass,0
#99 Crying Souls|Knobbelboy,0
#100 Poltergeist|Andromeda GMD,0
#101 classic|VERSU5,0
#102 SuperNova|Motu,0
#103 Sonic Wave Universe|HuyChoiGeoDat & more,0
#104 Sharp Minor|Giron & ASonicMen,0
#105 Classical (RayOriens)|RayOriens,0
#106 sharp|kaval,0
#107 tipo B|classic10,0
#108 Infernity|Jo2000,0
#109 Ultra Circles|iIiRulasiIi,0
#110 Haywire|Mega0of,0
#111 Broken Circles|Stutes & Abyssinia,0
#112 Ring Trick|Zoroa,0
#113 will ferrell|Elisione,0
#114 Sweet Dreams|TrueAspiral,0
#115 Silhouette|Havok,0
#116 Sparkling Hope|Vadi,0
#117 Astronaut 13 (Minesap)|Minesap,0
#118 Windy Circles|KeiAs,0
#119 Forward|joarZ & MaxiS9,0
#120 Fairydust|mkComic,0
#121 Fnafbass|ThatKai & Farting,0
#122 Astronaut 14|SirZaiss & Alfian10,0
#123 Paracosm XII|RheaSilvia,0
#124 Quasar|Allan,0
#125 Flashback|JustJohn,0
#126 Destroyed Circles|drigonic & more,0
#127 Mehdi|Carminius,0
#128 Trancerounds|STIKquestion,0
#129 Starr Circles|Jakalope & PurplePopcorn,0
#130 End of the Circles|Serponge,0
#131 Headrush|Toxic GD,0
#132 Despacito Circles|Terron, Darwin & Kips,0
#133 Azure|eddydo,0
#134 Nine Circles|Zobros,0
#135 Jawbreaker|ZenthicAlpha,0
#136 Golden Hope|Terron,0
#137 Classical (Hakkou)|Hakkou,0
#138 Dark Angels|GDTheTactiq,0
#139 Nomostros Cosmos|GamerKnight750,0
#140 Astronaut 13 (Dzeser)|Dzeser & VERSU5,0
#141 SlideTackleCirclesHi|pocke,0
#142 Circulatum|Avelinz & Xaverious,0
#143 Bass City|Sillow,0
#144 ACCELERATOR|rustere,0
#145 Broken Reality|Zerenity,0
#146 Blacklight|Pan,0
#147 Bakuretsu|Fairfax & RehanZ,0
#148 Evil|IiDeaychawooiI,0
#149 Tengu Wind|Shemo,0
#150 Sharp Reflex|FandaIsAFK,0
)LIST";

// lists already loaded since GD started (never freed, so nothing runs at exit)
static auto& s_cache = *new std::map<int, std::vector<Level>>();

// Spam Challenge List, including its legacy section (#71 onward)
static const char* SPAM = R"LIST(
#1 ​ soundcloud|DubbyBall,67949738
#2 ​ Fardstep|,69227013
#3 ​ LalalalalA|TDiamond,76972318
#4 ​ Cherimoya|,75420562
#5 ​ Crescent|,66688905
#6 ​ Sakupen Circles Spam|Joinmolten,74795166
#7 ​ Pepino|,75388088
#8 ​ Sonder|ramirezgdque,70750340
#9 ​ Ubongo Z|Pla,67446235
#10 ​ GARBANZO|Needless,64086732
#11 ​ dubby out of the jar|DubbyBall,69142850
#12 ​ chewy dubby uwu nomf|DubbyBall,68743483
#13 ​ Spotify|DubbyBall,66457944
#14 ​ what|UFokinWotM8,64228970
#15 ​ wings|9tn,71067484
#16 ​ MeowPau Challenge|SumRandomDude,68851217
#17 ​ WTF DUAL|9tn,68365457
#18 ​ IMBOREDSOSPAMLVLMADE|SumRandomDude,71928283
#19 ​ Ember|iMeowPau,67817078
#20 ​ CROQUETA|Needless,63820938
#21 ​ Cherry Spam|Needless,65621527
#22 ​ elementary for nxise|JoinMolten,71806672
#23 ​ zeriverdry verify|xdgdytque,69849286
#24 ​ Itgdssantfig|Inziz,67462089
#25 ​ Triple Spam Legend|NXISE,66254560
#26 ​ Garbanzo noclip|alyntbh,72198698
#27 ​ Cod Crack|Tap33,69103025
#28 ​ End Credits|JoinMolten,67355805
#29 ​ Execution|JoinMolten,66073198
#30 ​ hi bingus|IMeowPau,66543395
#31 ​ UROID|BensonGD,69063429
#32 ​ Granulation Chamber|SumRandomDude,68361521
#33 ​ Nxise Challenge|Needless,64920745
#34 ​ AFRICAN FINGERS|Needless,67086849
#35 ​ for elly|DubbyBall,66790282
#36 ​ Modded Minecraft|DubbyBall,65858208
#37 ​ blipblip|DubbyBall,65882035
#38 ​ this is top 20|Krixic,70002306
#39 ​ tcao blle|DubbyBall,66416671
#40 ​ eek xegdjytg aujgn|Inziz,66916819
#41 ​ Double Down|Cybermoth,69226236
#42 ​ KKKKKKKKKK|Slinky,65834836
#43 ​ for th3name|Th3Name,68546013
#44 ​ Fart Money|SumRandomDude,68434795
#45 ​ claw|9tn,71063033
#46 ​ beak|9tn,71066036
#47 ​ Ultra Obama Chall 2|BensonGD,66341096
#48 ​ Limbomination|Needless,67041839
#49 ​ Watermelon Spam|Needless,65288453
#50 ​ fried fingies|DubbyBall,68435132
#51 ​ why the spam|xdgdytque,66666321
#52 ​ Razor Sharp|IMeowPau,66436486
#53 ​ ABCD|Needless,63924172
#54 ​ Triple Spam God|UFokinWotM8,33398183
#55 ​ Car Door|sajoRnalA,69402738
#56 ​ Choripan|zLunar (On 9tn’s Account),67649648
#57 ​ Salami Slap|Mefist1c,70996890
#58 ​ Coconut Spam|Needless,64189690
#59 ​ Singularity Lol|AuraXaliav,71869310
#60 ​ Hazardous|JoinMolten,63499887
#61 ​ ip de lux|xdgdytque,70962373
#62 ​ LEBRON JAME|Gureishi,64359489
#63 ​ Chainsaw|NXISE,65719547
#64 ​ S3R3ND1P1TY|9tn,67393567
#65 ​ Drastic Industries|9tn,71924270
#66 ​ cCc Last Spam Miniwa|JoinMolten,64101174
#67 ​ Why the long what|UFokinWotM8,63180634
#68 ​ Framerate|cex,66610520
#69 ​ Cloudy Skies|Dxrkness,72155553
#70 ​ URMSSLG|Needless,64802301
#71 ​ MODERN VIP|SumRandomDude,67262498
#72 ​ Spam Death|nintenfox,64529938
#73 ​ Empanada|CrystalLunar,65743624
#74 ​ Bioody Bodis|zHowie,65993811
#75 ​ AfK|Tap33,67278115
#76 ​ agua|9tn,66883930
#77 ​ Spam for Allah|opakue,71327273
#78 ​ Toto|Needless,64262572
#79 ​ Pink|Needless,63369856
#80 ​ THROWIN NO MO HANDS|Nev9,68412395
#81 ​ Bayblade|IMeowPau,66254475
#82 ​Mysts Spider|Bleco327,68875311
#83 ​wowie|GDBentsagod,68245940
#84 ​j|Th3Name,65309647
#85 ​Spam Awaits|abcyes,66957467
#86 ​64Hz lmao|Alpa,66025597
#87 ​ noisypoopiecookie|opakue,70823231
#88 ​Trap|APiranhaPlant,66589913
#89 ​Why the long ddhmdpc|xdgdy tque,65580943
#90 ​FARTHABARTH|9tn,66478081
#91 ​ The Climatic Wave|Needless,64337110
#92 ​Knali Challenge|Needless,64866304
#93 ​ Needles never clear|Simplic,64780168
#94 ​ What The|UFokinWotM8,39145019
#95 ​ Joe Biden|Needless,64981543
#96 ​ The 12|Needless,63294025
#97 ​ Frames Per Second|NXISE,65306280
#98 ​ PAU|Slinky,65804878
#99 ​ ONC Redux|DubbyBall,65825845
#100 ​ Hertz|NXISE,65346664
#101 ​ You Never Clear|JoinMolten,64586422
#102 ​ Spam Legend|NXISE,64047984
#103 ​ Unnerfed Bird Mexico|NXISE,64858857
#104 ​ Easy Retention Spam|Needless,64943165
#105 ​ Coin Route|DerModster,64951127
#106 ​ FNM04 Maybe Clear|Simplic,64265662
#107 ​ Byto|Needless,64908917
#108 ​ Jawbreaker Spam|Needless,64350868
#109 ​ Chungus Vortex 4x|NXISE,64908917
#110 ​ Spam dot ogg X|Leify,63997500
#111 ​Spam Like Topi|Gamertopi,63296344
#112 ​Da Spam|Needless,63260892
#113 ​ Wave of Hell|JoinMolten,63579980
#114 Binbo Can BeAT|Needless,63943989
#115 ​Wave Spam God|Silliest,36200629
#116 Bioody Guy|zHowie,65234436
#117 ​Fractured Circles Sp|Needless,64337091
#118 poopoo challenge|Fnm04,64853629
#119 ​ poo challenge|Fnm04,64803655
#120 ​ Antawhatica|Nordd,64411943
#121 ​Adoption Challenge|JoinMolten,64158662
#122 ​ HS Mini Wave Rebirth|iNoMed,34174888
#123 ​ half space miniwave|Silliest,34123707
#124 ​ dual miniwave|Silliest,33200831
#125 ​ 1 space mini wave|Silliest,33200642
#126 ​ Straight Wave 2|Silliest,32843167
#127 ​invis straight wave|Silliest,32325701
#128 ​ The Dual|Needless,63378931
#129 ​ Calcium Hydrate Spam|NXISE,64660492
#130 ​ IS DEAD|Needless,64925154
#131 Wave Consistency V2|Jonas030405,62231266
#132 ​ Luck Challenge|JoinMolten,63229295
#133 ​ Problematic Spam|NXISE,64361378
#134 ​ Wave exe|Mang0XDX,65389504
)LIST";

// The Cube Challenge List (GDSR), verified placements only
static const char* CUBE = R"LIST(
#1 anodyne|zXdasfsa,105191372
#2 Final Fantasy|Telepracity,76767195
#3 Lust|nintenfox,139465319
#4 Solaria|Zenmode,116055074
#5 NcaT Challenge|Kolzaru,105336929
#6 Vomit Rose|Zenmode,103635148
#7 Evil Dezstro 2 verif|LunarLotus,122959208
#8 Feelings|flsey,113959254
#9 TSVESTA 2024|zNeon0,102477830
#10 C U H|AwesomeRobot20,101709974
#11 Taurus|IAmNot60Hz,88502390
#12 UNTIED|InfiniteParadox,146124900
#13 edgy level|cln1,79295100
#14 Challenge XIX|Gooey9,75585055
#15 The Furry Vaccine|Bigthunder556,69904617
#16 Chall List Smelly|Hyperbola,67536126
#17 KUBOID|Zenmode,81333322
#18 Cleveland Metal|ElohmroW,90026308
#19 Malawi|nintenfox,75460642
#20 kolbasa mastery|SeaWolfMikes,81181329
#21 The Anime Vaccine|Lavaclaw,86834978
#22 sHE forGOr|nintenfox,75293859
#23 YOUR BEST NIGHTMARE|Zenmode,72509947
#24 ghost birthdayyay|therandomstuff,92807133
#25 oh my days|Scorch9,81100924
#26 you hate zenmode|Zenmode,79110697
#27 Inchoation|AdqmGD,64773520
#28 H FINALE|cringmobilplayr,84728579
#29 Riboid|Maleg016,64276166
#30 Yeet Sauce|nintenfox,69781789
#31 Jumps Mastery|SeptaGon7,62628017
#32 Unnamed 2|DarkBear5,102567345
#33 dead light|Zenmode,81297789
#34 Dead Machinery|gnomegmd,67952479
#35 Cube breaker|Acraticq,74701941
#36 personal challenge|kywy,73291366
#37 First Circle|ParanoiacAK,62739200
#38 The Femboy Vaccine|Lavaclaw,66894065
#39 144 fps warm up|DarkBear5,124637924
#40 Crystal Caverns|h008,82199528
#41 Final Expression|Xyhil,81819247
#42 C Phonk|Maexchenoo9,99591786
#43 Dolphy Challenge 2|BiancaDiAngelo,60738687
#44 Pineapple III|Scorch9,138403512
#45 paracube reborn|dark52,141160663
#46 Neurotic|Zenmode,75617655
#47 challenge IX|Gooey9,58450559
#48 Abomination|bomf,60470113
#49 lost machinery|gmomegmd,74584246
#50 CCL NIGHTMARE|Zenmode,89982641
#51 Cube Timings 3|TomLeonardGD,64587327
#52 Heres a cube maze|Scorch9,69648692
#53 seawolfmikes challen|BiancaDiAngelo,86110082
#54 JaydenvdH balengu vo|Eliisie,81008189
#55 Chicken Disco|chi840cken,68679618
#56 void|Wolfza,81576694
#57 Heatless|LeleGqme,129352436
#58 the newest villain|GeniusGoldfish,90666242
#59 Hush|Zenmode,89804209
#60 Justoverandoveragain|Zenmode,79110075
#61 Horf|GDCaution,93014204
#62 Zenmode My Beloved|crimson1234,81754017
#63 MeatiusShutUp|Pixel YT,65957673
#64 somedude challenger|Scorch9,92835904
#65 square|Ray131,96964668
#66 abc|Zenmode,68965927
#67 El3tro Z|FutureOwl,75460074
#68 sunset sandstorm chal|Acraticq,73977442
#69 zebdode|Zenmode,90323143
#70 H O T|DxstGD,106337320
#71 rear landing place|Astralofy,84296179
#72 Silent Dance|Demonik12,93097131
#73 NOISEKILLER|zKeyleP,148451092
#74 christ challs|DragonPower1243,90311329
#75 X|Xyhil,73935493
#76 crazy timings|DragonPower1243,90242790
#77 Gooey Challenge|DenseCabbageGD,72390683
#78 Dark Caverns|zNeon0,93387550
#79 Never Make It|JoinMolten,65972310
#80 KubiKo|bl1tzr,94254448
#81 crafter never clear|Scorch9,72340362
#82 Iodide|Scorch9,90063141
#83 Iodine|Scorch9,67218009
#84 cube challenge|gnomegmd,72424269
#85 Leap|GeniusGoldfish,89997339
#86 Helios|Scorch9,74849083
#87 self destruct button|Scorch9,90689686
#88 kolbasa trainer|DragonPower1243,90361436
#89 DarkBear5 bday chall|Zenmode,111502743
#90 Orokana Seiko|Ghost713,83918708
#91 Quint Click|GeniusGoldfish,81500047
#92 Bongcloud|TheKappaCombs,91034410
#93 kavadadatrarisism v8|Zenmode,90726251
#94 CautionShutUp|Scorch9,71645013
#95 Party in my City|zNeon0,91297750
#96 paracuba|GMDCapybara,91486441
#97 NFL the Movie 106|Hit27,74452611
#98 dual cube challenge|GMDTurbo,74351544
#99 GREYS|chi840cken,70256432
#100 pain squared|Zenmode,90054104
#101 SWAY|Zenmode,90865166
#102 FrontFlip|zNeon0,74609167
#103 skit so challenge|xaern,96477035
#104 dinners ready|zNeon0,82449137
#105 endurable timings|Dragonpower1243,90665914
#106 Initial Illusion|Surv,91633938
#107 slop challeng|Dragonpower1243,90423317
#108 lolzaru isa ghoster|TheKappaCombs,92792654
#109 Perpenic x2|Scorch9,67264036
#110 Im Back|IAmNot60Hz,73234835
#111 clubstep copyable 4|Zenmode,90678599
#112 Defeated|Zenmode,74132731
#113 cubic root|Th13teen,73373785
#114 violence|zNeon0,90269896
#115 Corrosive Chasm|Th13teen,74750383
#116 Zenmode chal 5|Donayke,75066759
#117 Shine|GeniusGoldfish,81687407
#118 zenmode playground 3|Zenmode,90820227
#119 Challenge I|Gooey9,35954544
#120 SILENT tartarsauce|somedude420,66921199
#121 sc66cub|GeniusGoldfish,90365362
#122 Blokier|Scorch9,78414737
#123 the first variant|dtron99,90824291
#124 Wheretfdoipizza|GDCaution,73848151
#125 ccl obliteration|Scorch9,74750259
#126 glaggleland|GMDCapybara,90841953
#127 i need ccl points|Scorch9,74190373
#128 300 black men|Zenmode,90359222
#129 an old level buff|Scorch9,72825743
#130 paperHEADSHOT|Scorch9,73253137
#131 No Smoking|SocialCredit,73400732
#132 zenmode hecked|TheRandomStuff,82671350
#133 Soap shop|DarkBear5,81587110
#134 Time is eco jumps|DarkBear5,76871207
#135 ghos CANNOT clear|Scorch9,72894552
#136 kolbasa spinner|SeaWolfMikes,87136729
#137 Scorched|zNeon0,82792886
#138 Black Ice|Ray131,76770644
#139 Scorch VS Zenmode|Scorch9,92962260
#140 Fukushima Challenge|GDCaution,91911343
#141 Michigun trial|Gooey9,68629672
#142 6 seconds of pain|LegendNeedsHelp,67214351
#143 Plate Cha|Dragonpower1243,90506339
#144 September|torn49,107722559
#145 cranman 4|Crimson1234,91071992
#146 Chalice|Zeusdoesntexist,80302093
#147 NFL the movie 114|Hit27,77666389
#148 jackzilla training|Scorch9,90885572
#149 Gote|Zeusdoesntexist,79345907
#150 franzy bday|SeaWolfMikes,80463330
)LIST";

class ListScene : public CCLayer, public LevelManagerDelegate {
    static constexpr int PER_PAGE = 10;
    static constexpr float W = 356.f, H = 220.f;

    int m_index = -1; // -1 shows the menu of lists
    int m_page = 0;
    std::vector<Level> m_levels;
    async::TaskHolder<web::WebResponse> m_task;
    std::string m_key;
    async::TaskHolder<web::WebResponse> m_files[PER_PAGE];
    int m_pending = 0;
    GJListLayer* m_frame = nullptr;
    CCNode* m_rows = nullptr;
    CCLabelBMFont* m_status = nullptr;
    CCLabelBMFont* m_count = nullptr;

    bool isSearch() { return m_index >= 0 && !LISTS[m_index].url; }
    int total() {
        return m_index < 0 ? static_cast<int>(std::size(LISTS)) : static_cast<int>(m_levels.size());
    }
    int first() { return isSearch() ? 0 : m_page * PER_PAGE; }

    static CCMenu* makeMenu() {
        auto menu = CCMenu::create();
        menu->ignoreAnchorPointForPosition(false);
        menu->setAnchorPoint({0.f, 0.f});
        menu->setPosition({0.f, 0.f});
        return menu;
    }

    static void label(CCNode* parent, std::string const& text, char const* font, CCPoint pos, float scale, float maxWidth) {
        auto node = CCLabelBMFont::create(text.c_str(), font);
        node->setAnchorPoint({0.f, .5f});
        node->setPosition(pos);
        node->limitLabelWidth(maxWidth, scale, .1f);
        parent->addChild(node);
    }

    void button(CCSprite* sprite, SEL_MenuHandler handler, CCMenu* menu, CCPoint pos, int tag = 0) {
        auto item = CCMenuItemSpriteExtra::create(sprite, this, handler);
        item->setPosition(pos);
        item->setTag(tag);
        menu->addChild(item);
    }

    static std::string face(GJGameLevel* level) {
        if (level->m_stars.value() == 10) {
            int frame = 6; // hard
            switch (level->m_demonDifficulty) {
                case 3: frame = 7; break;  // easy
                case 4: frame = 8; break;  // medium
                case 5: frame = 9; break;  // insane
                case 6: frame = 10; break; // extreme
            }
            return fmt::format("difficulty_{:02}_btn2_001.png", frame);
        }
        if (level->m_autoLevel) return "difficulty_auto_btn_001.png";
        int average = std::clamp(static_cast<int>(level->getAverageDifficulty()), 0, 5);
        return fmt::format("difficulty_{:02}_btn_001.png", average);
    }

    void refresh() {
        m_rows->removeAllChildren();
        int begin = first();
        int end = std::min(begin + PER_PAGE, total());
        float rowH = m_index < 0 ? H / 3 : 90.f;
        float height = std::max(H, rowH * (end - begin));

        // anchor at 0,0 keeps the clipping area in the right place
        auto scroll = ScrollLayer::create({W, H});
        scroll->setAnchorPoint({0.f, 0.f});
        scroll->setPosition({0.f, 0.f});
        auto content = scroll->m_contentLayer;
        content->setContentSize({W, height});
        auto menu = makeMenu();
        // the scroll box hides children by their size, so cover every row
        menu->setContentSize({W, height});

        for (int i = begin; i < end; i++) {
            float y = height - rowH * (i - begin + 1);
            auto bg = CCLayerColor::create(
                i % 2 ? ccColor4B{194, 114, 62, 255} : ccColor4B{161, 88, 44, 255}, W, rowH - 1.f
            );
            bg->setAnchorPoint({0.f, 0.f});
            bg->setPosition({0.f, y});
            content->addChild(bg);

            if (m_index < 0) {
                label(bg, LISTS[i].name, "bigFont.fnt", {16.f, rowH / 2}, .8f, 245.f);
            } else {
                auto const& level = m_levels[i];
                auto rank = isSearch() ? level.name : fmt::format("#{} {}", i + 1, level.name);
                label(bg, rank, "bigFont.fnt", {70.f, 68.f}, .75f, 270.f);
                auto creator = level.creator;
                if (level.info) {
                    auto sprite = CCSprite::createWithSpriteFrameName(face(level.info).c_str());
                    sprite->setPosition({36.f, 52.f});
                    bg->addChild(sprite);
                    creator = std::string(level.info->m_creatorName);
                    label(bg, fmt::format("{} stars", level.info->m_stars.value()), "bigFont.fnt", {10.f, 14.f}, .4f, 55.f);
                    label(bg, fmt::format("{} downloads", level.info->m_downloads), "bigFont.fnt", {70.f, 18.f}, .35f, 140.f);
                }
                if (!creator.empty())
                    label(bg, "By " + creator, "goldFont.fnt", {70.f, 44.f}, .65f, 190.f);
                if (level.id > 0)
                    label(bg, fmt::format("ID {}", level.id), "chatFont.fnt", {215.f, 18.f}, .5f, 60.f);
            }
            button(ButtonSprite::create("View", "bigFont.fnt", "GJ_button_01.png", .8f),
                menu_selector(ListScene::onView), menu, {W - 42.f, y + rowH / 2 - (m_index < 0 ? 0.f : 8.f)}, i);
        }
        content->addChild(menu);
        m_rows->addChild(scroll);
        scroll->moveToTop();

        m_count->setString(fmt::format("Page {}", m_page + 1).c_str());
        m_status->setVisible(total() == 0);
    }

    void request(GJSearchObject* search) {
        m_key = search->getKey();
        auto manager = GameLevelManager::get();
        manager->m_levelManagerDelegate = this;
        manager->getOnlineLevels(search);
    }

    // asks GD for the levels on this page so ratings and creators are real
    void loadPage() {
        if (m_index < 0) return refresh();
        auto const& list = LISTS[m_index];
        if (isSearch()) {
            m_levels.clear();
            auto saved = Mod::get()->getSavedValue<std::string>(list.name);
            if (saved.empty() && list.demon == -1) saved = PILL;
            if (saved.empty() && list.demon == -2) saved = NINE;
            if (saved.empty() && list.demon == -3) saved = SPAM;
            if (saved.empty() && list.demon == -4) saved = CUBE;
            this->parse(saved);
            if (m_levels.empty()) {
                m_status->setString("Loading...");
                refresh();
                auto search = GJSearchObject::create(SearchType::MostLiked);
                search->m_searchQuery = list.query;
                if (list.demon) {
                    search->m_difficulty = "-2";
                    search->m_demonFilter = static_cast<decltype(search->m_demonFilter)>(list.demon);
                }
                search->m_page = m_page;
                return request(search);
            }
            // a pasted list replaces the search
            if (static_cast<size_t>(m_page * PER_PAGE) >= m_levels.size()) m_page = 0;
            auto start = static_cast<size_t>(m_page * PER_PAGE);
            auto stop = std::min<size_t>(start + PER_PAGE, m_levels.size());
            m_levels = std::vector<Level>(m_levels.begin() + start, m_levels.begin() + stop);
        }
        refresh();
        this->loadFiles();
    }

    // the Easy Demon List keeps each level's ID in its own file
    void loadFiles() {
        m_pending = 0;
        int page = m_page;
        std::vector<int> missing;
        for (int i = first(); i < std::min(first() + PER_PAGE, total()); i++)
            if (m_levels[i].id == 0 && !m_levels[i].slug.empty()) missing.push_back(i);
        if (missing.empty()) return this->requestPage();
        m_pending = static_cast<int>(missing.size());
        for (size_t n = 0; n < missing.size(); n++) {
            int i = missing[n];
            std::string base = LISTS[m_index].url; // same folder as _list.json
            std::string file; // web addresses can't contain spaces
            for (char c : m_levels[i].slug) file += c == ' ' ? std::string("%20") : std::string(1, c);
            auto url = base.substr(0, base.rfind('/') + 1) + file + ".json";
            m_files[n].spawn(web::WebRequest().get(url), [this, i, page](web::WebResponse res) {
                if (page != m_page) return;
                if (auto json = res.json(); res.ok() && json) {
                    auto data = json.unwrap();
                    // some sites write the ID as "text"
                    m_levels[i].id = data["id"].isString()
                        ? numFromString<int>(data["id"].asString().unwrapOr("")).unwrapOr(0)
                        : static_cast<int>(data["id"].asInt().unwrapOr(0));
                    m_levels[i].name = data["name"].asString().unwrapOr(m_levels[i].name);
                    m_levels[i].creator = data["author"].asString().unwrapOr("");
                }
                if (--m_pending == 0) {
                    refresh();
                    this->requestPage();
                }
            });
        }
    }

    void requestPage() {
        std::string ids;
        for (int i = first(); i < std::min(first() + PER_PAGE, total()); i++)
            if (m_levels[i].id > 0 && !m_levels[i].info) ids += (ids.empty() ? "" : ",") + std::to_string(m_levels[i].id);
        if (!ids.empty()) request(GJSearchObject::create(SearchType::Type19, ids));
    }

    void loadLevelsFinished(CCArray* levels, char const* key) override {
        if (m_key != key) return;
        bool fill = m_levels.empty();
        for (auto level : CCArrayExt<GJGameLevel*>(levels)) {
            int id = level->m_levelID.value();
            if (fill) m_levels.push_back({std::string(level->m_levelName), "", id, level});
            else for (auto& entry : m_levels) if (entry.id == id) entry.info = level;
        }
        refresh();
    }

    void loadLevelsFailed(char const* key) override {
        if (m_key == key) m_status->setString("No levels found");
    }

    void add(matjson::Value const& json) {
        auto const& array = json.contains("data") ? json["data"] : json;
        if (!array.isArray()) return;
        for (auto const& item : array) {
            if (m_levels.size() >= 150) break;
            if (item.isString()) {
                auto slug = item.asString().unwrapOr("");
                auto title = slug;
                std::replace(title.begin(), title.end(), '_', ' ');
                m_levels.push_back({title, "", 0, nullptr, slug});
                continue;
            }
            // the Impossible Levels List wraps each entry in "level"
            auto const& entry = item.contains("level") ? item["level"] : item;
            auto name = entry["name"].asString().unwrapOr("");
            if (name.empty()) continue;
            // each site names the ID and creator differently
            int id = static_cast<int>(entry["level_id"].asInt().unwrapOr(0));
            if (entry.contains("gdId")) id = static_cast<int>(entry["gdId"].asInt().unwrapOr(0));
            if (entry.contains("levelId")) id = numFromString<int>(entry["levelId"].asString().unwrapOr("")).unwrapOr(0);
            auto creator = entry["publisher"].asString().unwrapOr(entry["uploader"].asString().unwrapOr(""));
            m_levels.push_back({name, creator, id});
        }
    }

    // keeps a copy on the phone for a day (not for lists that load one file per level)
    void save() {
        if (m_levels.empty() || !m_levels[0].slug.empty()) return;
        std::string text;
        for (auto const& level : m_levels)
            text += fmt::format("{}|{},{}\n", level.name, level.creator, level.id);
        std::string name = LISTS[m_index].name;
        Mod::get()->setSavedValue<std::string>("copy-" + name, text);
        Mod::get()->setSavedValue<int64_t>("time-" + name, std::time(nullptr));
    }

    bool restore() {
        if (s_cache.contains(m_index)) {
            m_levels = s_cache[m_index];
            return true;
        }
        std::string name = LISTS[m_index].name;
        auto age = std::time(nullptr) - Mod::get()->getSavedValue<int64_t>("time-" + name);
        if (age > 86400) return false;
        this->parse(Mod::get()->getSavedValue<std::string>("copy-" + name));
        return !m_levels.empty();
    }

    void fetch(std::string const& url, bool secondPage) {
        m_task.spawn(web::WebRequest().get(url), [this, secondPage](web::WebResponse res) {
            auto json = res.json();
            if (!res.ok() || !json) return m_status->setString("Could not load list");
            this->add(json.unwrap());
            std::string base = LISTS[m_index].url;
            if (!secondPage && m_levels.size() == 100 && base.find("limit=100") != std::string::npos)
                return this->fetch(base.substr(0, base.find('?')) + "?limit=50&after=100", true);
            m_status->setString("No levels found");
            this->save();
            this->loadPage();
        });
    }

    // one level per line: Name, ID (top of the list first)
    void parse(std::string const& text) {
        m_levels.clear();
        std::istringstream lines(text);
        std::string line;
        while (m_levels.size() < 150 && std::getline(lines, line)) {
            auto comma = line.rfind(',');
            if (comma == std::string::npos) continue;
            auto digits = line.substr(comma + 1);
            std::erase_if(digits, [](char c) { return c < '0' || c > '9'; });
            auto id = numFromString<int>(digits).unwrapOr(0);
            auto name = line.substr(0, comma);
            std::string creator;
            if (auto bar = name.find('|'); bar != std::string::npos) {
                creator = name.substr(bar + 1);
                name.erase(bar);
            }
            m_levels.push_back({name, creator, id});
        }
    }

    bool init(int index) {
        if (!CCLayer::init()) return false;
        m_index = index;
        auto win = CCDirector::get()->getWinSize();
        this->addChild(createLayerBG(), -1);

        auto title = index < 0 ? "Level Lists" : LISTS[index].name;
        m_frame = GJListLayer::create(nullptr, title, {191, 114, 62, 255}, W, H, 0);
        m_frame->setPosition({(win.width - W) / 2, (win.height - H) / 2 - 5.f});
        this->addChild(m_frame);
        m_rows = CCNode::create();
        m_frame->addChild(m_rows);

        m_status = CCLabelBMFont::create("Loading...", "bigFont.fnt");
        m_status->setScale(.5f);
        m_status->setPosition({W / 2, H / 2});
        m_frame->addChild(m_status, 5);

        m_count = CCLabelBMFont::create("", "goldFont.fnt");
        m_count->setAnchorPoint({1.f, 1.f});
        m_count->setScale(.5f);
        m_count->setPosition({win.width - 7.f, win.height - 3.f});
        this->addChild(m_count);

        auto menu = makeMenu();
        this->addChild(menu);
        button(CCSprite::createWithSpriteFrameName("GJ_arrow_01_001.png"), menu_selector(ListScene::onBack), menu, {25.f, win.height - 25.f});
        button(CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png"), menu_selector(ListScene::onPrev), menu, {25.f, win.height / 2});
        auto next = CCSprite::createWithSpriteFrameName("GJ_arrow_03_001.png");
        next->setFlipX(true);
        button(next, menu_selector(ListScene::onNext), menu, {win.width - 25.f, win.height / 2});

        if (isSearch()) {
            auto paste = ButtonSprite::create("Paste", "bigFont.fnt", "GJ_button_02.png", .8f);
            paste->setScale(.7f);
            button(paste, menu_selector(ListScene::onPaste), menu, {win.width - 40.f, 25.f});
        }

        this->setKeypadEnabled(true);
        if (index >= 0 && LISTS[index].url && this->restore()) {
            this->loadPage();
        } else if (index >= 0 && LISTS[index].url) {
            refresh();
            this->fetch(LISTS[index].url, false);
        } else {
            this->loadPage();
        }
        return true;
    }

    void turn(int step) {
        int pages = std::max(1, (total() + PER_PAGE - 1) / PER_PAGE);
        if (isSearch()) m_page = std::max(0, m_page + step);
        else m_page = (m_page + step + pages) % pages;
        loadPage();
    }
    void onPrev(CCObject*) { turn(-1); }
    void onNext(CCObject*) { turn(1); }

    void onPaste(CCObject*) {
        auto text = utils::clipboard::read();
        m_levels.clear();
        this->parse(text);
        if (m_levels.empty())
            FLAlertLayer::create("Nothing added", "Copy lines like: Name, 12345", "OK")->show();
        else
            Mod::get()->setSavedValue<std::string>(LISTS[m_index].name, text);
        m_page = 0;
        loadPage();
    }

    void onView(CCObject* sender) {
        int i = sender->getTag();
        if (m_index < 0) return open(i);
        auto const& level = m_levels[i];
        CCScene* scene = nullptr;
        if (level.info) scene = LevelInfoLayer::scene(level.info, false);
        else if (level.id > 0)
            scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::Search, std::to_string(level.id)));
        else {
            // no ID: drop the rank and any "(...)" note, then search by name
            auto query = level.name;
            if (query.starts_with("#")) query.erase(0, query.find(' ') + 1);
            if (auto note = query.find(" ("); note != std::string::npos) query.erase(note);
            scene = LevelBrowserLayer::scene(GJSearchObject::create(SearchType::Search, query));
        }
        if (scene) CCDirector::get()->pushScene(CCTransitionFade::create(.5f, scene));
    }

    void onBack(CCObject*) {
        CCDirector::get()->popSceneWithTransition(.5f, PopTransition::kPopTransitionFade);
    }
    void keyBackClicked() override { onBack(nullptr); }

public:
    ~ListScene() {
        if (m_index >= 0 && LISTS[m_index].url && !m_levels.empty()) s_cache[m_index] = m_levels;
        auto manager = GameLevelManager::get();
        if (manager->m_levelManagerDelegate == this) manager->m_levelManagerDelegate = nullptr;
    }

    static void open(int index) {
        auto layer = new ListScene();
        if (!layer->init(index)) return delete layer;
        layer->autorelease();
        auto scene = CCScene::create();
        scene->addChild(layer);
        CCDirector::get()->pushScene(CCTransitionFade::create(.5f, scene));
    }
};

// Adds the star to Global List Integration's demonlist screen
static bool isDemonlist(CCNode* node) {
    if (auto label = typeinfo_cast<CCLabelBMFont*>(node))
        if (std::string(label->getString()) == "Global Demonlist") return true;
    for (auto child : CCArrayExt<CCNode*>(node->getChildren()))
        if (isDemonlist(child)) return true;
    return false;
}

class StarButton : public CCMenu {
public:
    static StarButton* create() {
        auto menu = new StarButton();
        menu->init();
        menu->autorelease();
        menu->ignoreAnchorPointForPosition(false);
        menu->setAnchorPoint({0.f, 0.f});
        menu->setPosition({0.f, 0.f});
        auto sprite = CircleButtonSprite::createWithSpriteFrameName("GJ_starsIcon_001.png");
        sprite->setScale(.8f);
        auto button = CCMenuItemSpriteExtra::create(sprite, menu, menu_selector(StarButton::onOpen));
        button->setPosition({30.f, 72.f}); // just above the info button
        menu->addChild(button);
        return menu;
    }
    void onOpen(CCObject*) { ListScene::open(-1); }
};

class $modify(CCScheduler) {
    void update(float dt) {
        CCScheduler::update(dt);
        static float timer = 0.f;
        if ((timer += dt) < .25f) return;
        timer = 0.f;
        auto scene = CCDirector::get()->getRunningScene();
        if (!scene || typeinfo_cast<CCTransitionScene*>(scene)) return;
        if (scene->getChildByID("more-lists-star"_spr) || !isDemonlist(scene)) return;
        auto star = StarButton::create();
        star->setID("more-lists-star"_spr);
        scene->addChild(star, 50);
    }
};
