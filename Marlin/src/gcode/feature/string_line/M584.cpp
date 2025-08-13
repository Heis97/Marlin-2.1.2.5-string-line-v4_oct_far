#include "../../../inc/MarlinConfig.h"
#include "../../gcode.h"
#include "../../../module/planner.h"
#include "../../../module/string_periphery.h"

void GcodeSuite::M584() {
  //string a--------------------------------------
  if (parser.seen('A') && parser.seen('O'))  string_manager.force_off_0 = parser.longval('O'); 
  if (parser.seen('A') && parser.seen('K'))  string_manager.koef_v_tens_a = parser.floatval('K');
  if (parser.seen('A') && parser.seen('D'))  string_manager.default_steps_mm_a  = parser.floatval('D');
  if (parser.seen('A') && parser.seen('F'))  string_manager.force_dest_a  = parser.floatval('F');
  if (parser.seen('A') && parser.seen('S'))  string_manager.force_sign_0  = parser.intval('S');

  //string b--------------------------------------
  if (parser.seen('B') && parser.seen('O'))  string_manager.force_off_1 = parser.longval('O'); 
  if (parser.seen('B') && parser.seen('K'))  string_manager.koef_v_tens_b = parser.floatval('K');
  if (parser.seen('B') && parser.seen('D'))  string_manager.default_steps_mm_b  = parser.floatval('D');
  if (parser.seen('B') && parser.seen('F'))  string_manager.force_dest_b  = parser.floatval('F');
  if (parser.seen('B') && parser.seen('S'))  string_manager.force_sign_1  = parser.intval('S');

  //string c--------------------------------------
  if (parser.seen('C') && parser.seen('O'))  string_manager.force_off_2 = parser.longval('O'); 
  if (parser.seen('C') && parser.seen('K'))  string_manager.koef_v_tens_c = parser.floatval('K');
  if (parser.seen('C') && parser.seen('D'))  string_manager.default_steps_mm_c  = parser.floatval('D');
  if (parser.seen('C') && parser.seen('F'))  string_manager.force_dest_c  = parser.floatval('F');
  if (parser.seen('C') && parser.seen('S'))  string_manager.force_sign_2 = parser.intval('S');

  //string u--------------------------------------
  if (parser.seen('U') && parser.seen('V'))  string_manager.speed_koef  = parser.floatval('V');

}
