/* The battle scenes (0x4E1350-0x519B90; region H owns this header): one original object per battle map, from map 27
 * (src/auto/text_004E1350.cpp) down to map 1 (text_00514F70), then their shared code (text_005178A0, text_00519870).
 * The install has each map's data in SAKURA2/MAP/MAPnn and its scenes' sprites in SAKURA2/EVENT/MAPnn; the scenes'
 * own data files (EVSmmnnn.BIN: map mm, event nnn; "EVS15102.BIN" is map 15's event 102) are built into the PC
 * version, so their loaders (EventLoadBin, event.h) are stubs.
 *
 * A map's object has, in this order of its .data:
 *   - the lists of lines its events show (EventLine[], a -1 face ends them; EventMessages shows one, line by line),
 *   - the procs of its event units (g_mapNNUnitProcs: the units 0x50, 0x51 ... of the events, SetEventActorProcs sets
 *     them; RunEventActor calls proc[id - 0x50] every frame),
 *   - its events' conditions (strings: "PP(IKA)&R(20);" ...; parsed by yyparse. The characters are IOG
 *     Ogami, ISA Sakura, ISU Sumire, IMA Maria, IIR Iris, IKO Kohran, IKA Kanna),
 *   - and in .rdata its events (g_mapNNEvents, EventEntry[], ended by a 0 play), which StartMapNNEvents hands to
 *     the SLG's event check (SlgStartEvents, "Slg::EventCheck").
 * StartSceneEvents (text_004E1350) runs the start of the map being played: g_sceneStarts[map - 1].
 *
 * An event plays as a state machine on g_eventStep (event.h); its function is MapNNEventXXX, XXX its number in the
 * events table (the number less mm * 1000; numbers outside mm's thousand are kept whole: Map06Event3393). The events
 * 500-505, 520-525, 530-535 and 600-606 (or 610-616) of most maps are one per character (500: "NP(ISA)",
 * 501: "NP(ISU)" ...: Sakura, Sumire, Maria, Iris, Kanna, Kohran; 6x0/6x1-6x6 Ogami first). */
#ifndef SCENE_H
#define SCENE_H
#include "layout.h"

/* EventEntry (the events' table entry), EventWalk and EventLine are event.h's: scene.h takes those types of event.h alone, so
 * the scene files' own declarations of the commands stay as they are until a file adopts all of event.h. */
#define EVENT_ENTRY_ONLY
#include "event.h"
#undef EVENT_ENTRY_ONLY

#endif
