// io_port_init @ 0e69c4  (132 bytes)

/* Safe port state at boot & shutdown: configures P2/P3/P4/P6/P7/P8 directions, safe levels &
   push-pull ODPx, sets main relay v_odrvA_out (0xFDC4)=0x0100, sends ASIC init frame via 0e6bf4
   (S75 0963b8) */

void io_port_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  
  DAT_00fdc2 = 0;
  __atomic(1);
  uVar2 = P2;
  P2 = uVar2 & 0xfffb | 4;
  uVar2 = DP2;
  DP2 = uVar2 & 0xfffb | 4;
  uVar2 = P3;
  P3 = uVar2 & 0xff17 | 0xf8;
  uVar2 = DP3;
  DP3 = uVar2 & 0xff07 | 0xf8;
  uVar2 = P2;
  P2 = uVar2 & 0xf4ff | 0xa00;
  uVar2 = DP2;
  DP2 = uVar2 & 0xf4ff | 0xb00;
  uVar2 = P3;
  P3 = uVar2 & 0x6fff;
  uVar2 = DP3;
  DP3 = uVar2 & 0x6fff | 0x9000;
  uVar2 = P4;
  P4 = uVar2 & 0xffbf | 0xc0;
  uVar2 = DP4;
  DP4 = uVar2 & 0xff3f | 0xc0;
  uVar2 = P6;
  P6 = uVar2 & 0xff27 | 0xf8;
  uVar2 = DP6;
  DP6 = uVar2 & 0xff07 | 0xf8;
  uVar2 = P7;
  P7 = uVar2 | 0x80;
  uVar2 = DP7;
  DP7 = uVar2 & 0xff7f | 0x80;
  uVar2 = P8;
  P8 = uVar2 | 1;
  uVar2 = DP8;
  DP8 = uVar2 & 0xfffe | 1;
  __atomic(1);
  uVar2 = DP2;
  DP2 = uVar2 | 4;
  uVar2 = DP3;
  DP3 = uVar2 | 0xf8;
  uVar2 = DP2;
  DP2 = uVar2 & 0xf4ff;
  uVar2 = DP3;
  DP3 = uVar2 & 0x6fff;
  uVar2 = DP6;
  DP6 = uVar2 | 0xf8;
  uVar2 = DP7;
  DP7 = uVar2 | 0x80;
  uVar2 = DP8;
  DP8 = uVar2 | 1;
  v_odrvA_out = 0x100;
  uVar1 = v_odrvA_out;
  io_odrvA_cfg_send(uVar1);
  return;
}


/* ---- disassembly ----
0e69c4  mov 0xfdc2,0xff1c
0e69c8  atomic #0x1
0e69ca  bfldl 0xffc0,#0x4,#0x4
0e69ce  bfldl 0xffc2,#0x4,#0x4
0e69d2  bfldl 0xffc4,#0xe8,#0xf8
0e69d6  bfldl 0xffc6,#0xf8,#0xf8
0e69da  bfldh 0xffc0,#0xb,#0xa
0e69de  bfldh 0xffc2,#0xb,#0xb
0e69e2  bfldh 0xffc4,#0x90,#0x0
0e69e6  bfldh 0xffc6,#0x90,#0x90
0e69ea  bfldl 0xffc8,#0x40,#0xc0
0e69ee  bfldl 0xffca,#0xc0,#0xc0
0e69f2  bfldl 0xffcc,#0xd8,#0xf8
0e69f6  bfldl 0xffce,#0xf8,#0xf8
0e69fa  bfldl 0xffd0,#0x0,#0x80
0e69fe  bfldl 0xffd2,#0x80,#0x80
0e6a02  bfldl 0xffd4,#0x0,#0x1
0e6a06  bfldl 0xffd6,#0x1,#0x1
0e6a0a  atomic #0x1
0e6a0c  extr #0x1
0e6a0e  bfldl 0xffc2,#0x0,#0x4
0e6a12  extr #0x1
0e6a14  bfldl 0xffc6,#0x0,#0xf8
0e6a18  extr #0x1
0e6a1a  bfldh 0xffc2,#0xb,#0x0
0e6a1e  extr #0x1
0e6a20  bfldh 0xffc6,#0x90,#0x0
0e6a24  extr #0x1
0e6a26  bfldl 0xffce,#0x0,#0xf8
0e6a2a  extr #0x1
0e6a2c  bfldl 0xffd2,#0x0,#0x80
0e6a30  extr #0x1
0e6a32  bfldl 0xffd6,#0x0,#0x1
0e6a36  mov r4,#0x100
0e6a3a  mov 0xfdc4,r4
0e6a3e  mov r12,0xfdc4
0e6a42  calls 0x0e6bf4
0e6a46  rets
*/
