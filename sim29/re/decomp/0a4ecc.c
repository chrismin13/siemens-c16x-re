// can_tx_send_frame @ 0a4ecc  (132 bytes)

/* Sends CAN1 TX frame for API index R12 via can_api_request 0e4200 (code 0x14, DLC from
   0x904C6+idx*18+5); for idx 0x18 (ID 0x040 PATS TX) copies 0xF3DF..0xF3E6 unless 0xFD22.10 set */

void can_tx_send_frame(byte param_1)

{
  ushort uVar1;
  
  DAT_00c934 = 0x14;
  DAT_00c937 = *(undefined1 *)((uint3)((ushort)param_1 * 0x12 + 0x44cb & 0x3fff) + 0xf0000);
  DAT_00c936 = param_1;
  if ((param_1 == 0x18) && (uVar1 = v_mon_flags_fd22, (uVar1 & 0x400) == 0)) {
    DAT_00c938 = DAT_00f3df;
    DAT_00c939 = DAT_00f3e0;
    DAT_00c93a = DAT_00f3e1;
    DAT_00c93b = DAT_00f3e2;
    DAT_00c93c = DAT_00f3e3;
    DAT_00c93d = DAT_00f3e4;
    DAT_00c93e = DAT_00f3e5;
    DAT_00c93f = DAT_00f3e6;
  }
  can_api_request(0xc934);
  return;
}


/* ---- disassembly ----
0a4ecc  mov [-r0],r9
0a4ece  mov [-r0],r6
0a4ed0  mov r6,r12
0a4ed2  mov r9,#0x44c6
0a4ed6  movbz r4,RL6
0a4ed8  mov r5,r4
0a4eda  shl r5,#0x3
0a4edc  add r5,r4
0a4ede  shl r5,#0x1
0a4ee0  add r9,r5
0a4ee2  movb RL4,#0x14
0a4ee6  movb 0xc934,RL4
0a4eea  movb RL5,[r9+#0x5]
0a4eee  movb 0xc937,RL5
0a4ef2  movb 0xc936,RL6
0a4ef6  cmpb RL6,#0x18
0a4efa  jmpr cc_EQ,0x0a4efe
0a4efc  jmpr cc_UC,0x0a4f42
0a4efe  LAB_0a4efe: jb 0xfd22.0xa,0x0a4f42
0a4f02  movb RL4,0xf3df
0a4f06  movb 0xc938,RL4
0a4f0a  movb RL5,0xf3e0
0a4f0e  movb 0xc939,RL5
0a4f12  movb RL3,0xf3e1
0a4f16  movb 0xc93a,RL3
0a4f1a  movb RL2,0xf3e2
0a4f1e  movb 0xc93b,RL2
0a4f22  movb RL1,0xf3e3
0a4f26  movb 0xc93c,RL1
0a4f2a  movb RL4,0xf3e4
0a4f2e  movb 0xc93d,RL4
0a4f32  movb RL4,0xf3e5
0a4f36  movb 0xc93e,RL4
0a4f3a  movb RL4,0xf3e6
0a4f3e  movb 0xc93f,RL4
0a4f42  LAB_0a4f42: mov r12,#0xc934
0a4f46  calls 0x0e4200
0a4f4a  mov r6,[r0+]
0a4f4c  mov r9,[r0+]
0a4f4e  rets
*/
