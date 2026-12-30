// can_app_vars_init @ 0a69de  (38 bytes)

/* Initializes CAN1 app variables on boot (0xE0B6=0xFF, 0xC95C/5E/62=0xFFFF, 0xE0A7=0xFE,
   0xC95A=0xC956, 0xE0A4=0xFF) */

void can_app_vars_init(void)

{
  undefined2 uVar1;
  
  DAT_00e0b6 = 0xff;
  v_can_abs_vss = 0xffff;
  v_can_esp_tq_req = 0xffff;
  v_can_fuel_level = 0xfe;
  DAT_00c962 = 0xffff;
  uVar1 = DAT_00c956;
  DAT_00c95a = uVar1;
  DAT_00e0a4 = 0xff;
  return;
}


/* ---- disassembly ----
0a69de  movb 0xe0b6,0xff1e
0a69e2  mov 0xc95c,0xff1e
0a69e6  mov 0xc95e,0xff1e
0a69ea  movb RL4,#0xfe
0a69ee  movb 0xe0a7,RL4
0a69f2  mov 0xc962,0xff1e
0a69f6  mov r4,0xc956
0a69fa  mov 0xc95a,r4
0a69fe  movb 0xe0a4,0xff1e
0a6a02  rets
*/
