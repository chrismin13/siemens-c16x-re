// inj_diag_init @ 0b7dcc  (82 bytes)

/* Cold init (0dd90c): sync confirmed injector DTC bits from 0x926FA/704/70E/718 into 0xFD3E.8..11
    */

void inj_diag_init(void)

{
  undefined2 uVar1;
  ushort uVar2;
  ushort uVar3;
  
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_inj_cut_flags;
  uVar3 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xfeff | ((uVar3 & 0x40) >> 6) << 8;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_inj_cut_flags;
  uVar3 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xfdff | ((uVar3 & 0x40) >> 6) << 9;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_inj_cut_flags;
  uVar3 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xfbff | ((uVar3 & 0x40) >> 6) << 10;
  uVar1 = PSW;
  uVar2 = PSW;
  uVar3 = PSW;
  PSW = uVar3 & 0xffbf | ((uVar2 & 8) >> 3 ^ 1) << 6;
  uVar1 = v_inj_cut_flags;
  uVar3 = PSW;
  uVar2 = v_inj_cut_flags;
  v_inj_cut_flags = uVar2 & 0xf7ff | ((uVar3 & 0x40) >> 6) << 0xb;
  return;
}


/* ---- disassembly ----
0b7dcc  mov r4,0x66fa
0b7dd0  mov r5,[r4]
0b7dd2  shr r5,#0x8
0b7dd4  and r5,#0x1
0b7dd6  cmp r5,#0x0
0b7dd8  bmovn 0xff10.0x6,0xff10.0x3
0b7ddc  bmov 0xfd3e.0x8,0xff10.0x6
0b7de0  mov r5,0x6704
0b7de4  mov r2,[r5]
0b7de6  shr r2,#0x8
0b7de8  and r2,#0x1
0b7dea  cmp r2,#0x0
0b7dec  bmovn 0xff10.0x6,0xff10.0x3
0b7df0  bmov 0xfd3e.0x9,0xff10.0x6
0b7df4  mov r2,0x670e
0b7df8  mov r3,[r2]
0b7dfa  shr r3,#0x8
0b7dfc  and r3,#0x1
0b7dfe  cmp r3,#0x0
0b7e00  bmovn 0xff10.0x6,0xff10.0x3
0b7e04  bmov 0xfd3e.0xa,0xff10.0x6
0b7e08  mov r3,0x6718
0b7e0c  mov r1,[r3]
0b7e0e  shr r1,#0x8
0b7e10  and r1,#0x1
0b7e12  cmp r1,#0x0
0b7e14  bmovn 0xff10.0x6,0xff10.0x3
0b7e18  bmov 0xfd3e.0xb,0xff10.0x6
0b7e1c  rets
*/
