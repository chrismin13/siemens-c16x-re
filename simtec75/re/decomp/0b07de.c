// can_tx_410 @ 0b07de  (152 bytes)

/* builder id 0x410 (100 ms, 7 B): status, speed km/h*128, distance pulse accumulators 0xD162/0xD164
    */

void can_tx_410(void)

{
  ushort uVar1;
  ushort uVar2;
  undefined1 local_2;
  undefined1 local_1;
  
  uVar2 = PSW;
  if (300 / DAT_093356 == DAT_00d132) {
    v_can_rx_flags = v_can_rx_flags | 0x5000;
    v_wheel_dist_b = 0;
    v_wheel_dist_a = 0;
  }
  if (DAT_00d132 != 0) {
    DAT_00d132 = DAT_00d132 - 1;
  }
  DAT_00fdb2 = 0;
  if ((v_can_flags & 0x2000) != 0) {
    DAT_00fdb2 = ((DAT_00fda0 & 8) >> 3) << 7 | ((v_can_rx_flags & 0x2000) >> 0xd) << 6 |
                 (v_can_rx_flags >> 0xf) << 4;
  }
  uVar1 = PSW & 4;
  PSW = PSW & 0xffbf | ((v_can_flags & 0x2000) >> 0xd ^ 1) << 6;
  DAT_00fdb2 = DAT_00fdb2 | (uVar1 >> 2) << 5 | ((uVar2 & 4) >> 2) << 3;
  uVar2 = DAT_00fdb2;
  v_can_tx_buf = (undefined1)DAT_00fdb2;
  local_1 = (undefined1)(((ushort)v_vehicle_speed << 7) >> 8);
  DAT_00d125 = local_1;
  local_2 = (undefined1)((ushort)v_vehicle_speed << 7);
  DAT_00d126 = local_2;
  DAT_00d127 = v_wheel_dist_a._1_1_;
  DAT_00d128 = (undefined1)v_wheel_dist_a;
  DAT_00d129 = v_wheel_dist_b._1_1_;
  DAT_00d12a = (undefined1)v_wheel_dist_b;
  DAT_00fdb2 = uVar2;
  return;
}


/* ---- disassembly ----
0b07de  sub r0,#0x2
0b07e0  movbz r12,0xb356
0b07e4  mov 0xfe0e,#0x12c
0b07e8  div r12
0b07ea  mov r13,0xfe0e
0b07ee  cmp r13,0xd132
0b07f2  jmpr cc_NE,0x0b0800
0b07f4  bset 0xfd38.0xe
0b07f6  bset 0xfd38.0xc
0b07f8  mov 0xd164,0xff1c
0b07fc  mov 0xd162,0xff1c
0b0800  LAB_0b0800: mov r12,0xd132
0b0804  jmpr cc_EQ,0x0b080a
0b0806  add 0xd132,0xff1e
0b080a  LAB_0b080a: mov 0xfdb2,0xff1c
0b080e  jnb 0xfd36.0xd,0x0b081e
0b0812  bmov 0xfdb2.0x7,0xfda0.0x3
0b0816  bmov 0xfdb2.0x6,0xfd38.0xd
0b081a  bmov 0xfdb2.0x4,0xfd38.0xf
0b081e  LAB_0b081e: bmovn 0xff10.0x6,0xfd36.0xd
0b0822  bcmp 0xfd38.0xc,0xff10.0x6
0b0826  bmov 0xfdb2.0x5,0xff10.0x2
0b082a  bmovn 0xff10.0x6,0xfd36.0xd
0b082e  bcmp 0xfd38.0xe,0xff10.0x6
0b0832  bmov 0xfdb2.0x3,0xff10.0x2
0b0836  movb RL1,0xfdb2
0b083a  movb 0xd124,RL1
0b083e  movbz r12,0xcbc6
0b0842  shl r12,#0x7
0b0844  mov [r0],r12
0b0846  movb RL2,[r0+#0x1]
0b084a  movb 0xd125,RL2
0b084e  movb 0xd126,[r0]
0b0852  movb RL3,0xd163
0b0856  movb 0xd127,RL3
0b085a  movb RL4,0xd162
0b085e  movb 0xd128,RL4
0b0862  movb RL5,0xd165
0b0866  movb 0xd129,RL5
0b086a  movb RL1,0xd164
0b086e  movb 0xd12a,RL1
0b0872  add r0,#0x2
0b0874  rets
*/
