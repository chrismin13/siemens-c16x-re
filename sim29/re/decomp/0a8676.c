// cool_fan_diag_boot_init @ 0a8676  (42 bytes)

/* Boot init (0dd90c): initializes fan output-stage fault flags 0xFD28.0 (PWM mode, DTC 0x5A) and
   0xFD28.1 (relay mode, DTC 0x5B) from DTC status words */

void cool_fan_diag_boot_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_fan_evap_flags_fd28;
  uVar3 = PSW;
  uVar2 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar2 & 0xfffe | (uVar3 & 0x40) >> 6;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_fan_evap_flags_fd28;
  uVar3 = PSW;
  uVar2 = v_fan_evap_flags_fd28;
  v_fan_evap_flags_fd28 = uVar2 & 0xfffd | ((uVar3 & 0x40) >> 6) << 1;
  return;
}


/* ---- disassembly ----
0a8676  mov r4,0x66a0
0a867a  mov r5,[r4]
0a867c  shr r5,#0x8
0a867e  and r5,#0x1
0a8680  cmp r5,#0x0
0a8682  bmovn 0xff10.0x6,0xff10.0x3
0a8686  bmov 0xfd28.0x0,0xff10.0x6
0a868a  mov r5,0x66aa
0a868e  mov r2,[r5]
0a8690  shr r2,#0x8
0a8692  and r2,#0x1
0a8694  cmp r2,#0x0
0a8696  bmovn 0xff10.0x6,0xff10.0x3
0a869a  bmov 0xfd28.0x1,0xff10.0x6
0a869e  rets
*/
