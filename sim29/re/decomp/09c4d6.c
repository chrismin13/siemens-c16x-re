// cool_byp_diag_kl15_init @ 09c4d6  (22 bytes)

/* KL15-on init (0ddb62): refreshes DTC 0x59 status bit 8 into 0xFD14.3 */

ushort cool_byp_diag_kl15_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_tq_revlim_ac_flags;
  uVar3 = PSW;
  uVar2 = v_tq_revlim_ac_flags;
  v_tq_revlim_ac_flags = uVar2 & 0xfff7 | ((uVar3 & 0x40) >> 6) << 3;
  return *(ushort *)((uint3)((ushort)PTR_DAT_092696 & 0x3fff) + 0xf0000) >> 8 & 1;
}


/* ---- disassembly ----
09c4d6  mov r4,0x6696
09c4da  mov r5,[r4]
09c4dc  shr r5,#0x8
09c4de  and r5,#0x1
09c4e0  cmp r5,#0x0
09c4e2  bmovn 0xff10.0x6,0xff10.0x3
09c4e6  bmov 0xfd14.0x3,0xff10.0x6
09c4ea  rets
*/
