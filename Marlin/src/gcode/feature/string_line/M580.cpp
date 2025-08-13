#include "../../../inc/MarlinConfig.h"
#include "../../gcode.h"
#include "../../../module/planner.h"
#include "../../../module/string_periphery.h"

//main_plate
void GcodeSuite::M580() {

//-------------------Y-----------------------
 if (parser.seen('Y'))                      string_manager.feed_pound_move = parser.intval('Y');
 if (parser.seen('Y') && parser.seen('D'))  string_manager.dir_y = parser.intval('D');
//-------------------Z-----------------------
 if (parser.seen('Z'))                      string_manager.karet_move = parser.intval('Z');
 if (parser.seen('Z') && parser.seen('D'))  string_manager.dir_z = parser.intval('D');
//-------------------A-----------------------
 if (parser.seen('A'))                      string_manager.string_move_second_0 = parser.intval('A');
 if (parser.seen('A') && parser.seen('D'))  string_manager.dir_a = parser.intval('D');
//-------------------B-----------------------
 if (parser.seen('B'))                      string_manager.string_move_second_1 = parser.intval('B');
 if (parser.seen('B') && parser.seen('D'))  string_manager.dir_b = parser.intval('D');
//-------------------C-----------------------
 if (parser.seen('C'))                      string_manager.string_move_second_2 = parser.intval('C');
 if (parser.seen('C') && parser.seen('D'))  string_manager.dir_c = parser.intval('D');
 //-------------------C-----------------------
 if (parser.seen('U'))                      string_manager.string_move = parser.intval('U');
 if (parser.seen('U') && parser.seen('D'))  string_manager.dir_u = parser.intval('D');
}
