// diag_hist_live_pack @ 09f7c8  (558 bytes)

/* Helper (09fc80): populates engineering/black-box status buffer 0xE044..0xE05E from 0xFDF2, L2
   fault flags 0xFDC6/C8/CA, and EEPROM/system state before KWP $21 LID 0x94..0x99 gather */

void diag_hist_live_pack(void)

{
  undefined2 uVar1;
  ushort uVar2;
  undefined2 uVar3;
  undefined1 uVar4;
  ushort uVar5;
  
  uVar1 = DAT_00f72c;
  uVar3 = DAT_00f72e;
  DAT_00c916 = uVar1;
  DAT_00c918 = uVar3;
  uVar2 = v_diag_hist_flags;
  DAT_00e04f = (char)((uVar2 & 4) >> 2);
  uVar2 = v_diag_hist_flags;
  DAT_00e044 = (char)((uVar2 & 0x10) >> 4);
  uVar2 = v_diag_hist_flags;
  DAT_00e045 = (char)((uVar2 & 0x20) >> 5);
  uVar2 = v_diag_hist_flags;
  DAT_00e046 = (char)((uVar2 & 0x40) >> 6);
  uVar2 = v_diag_hist_flags;
  DAT_00e047 = (char)((uVar2 & 0x80) >> 7);
  uVar1 = v_diag_hist_flags;
  DAT_00e048 = (byte)((ushort)uVar1 >> 8) & 1;
  uVar1 = v_diag_hist_flags;
  DAT_00e049 = ((byte)((ushort)uVar1 >> 8) & 2) >> 1;
  uVar1 = v_diag_hist_flags;
  DAT_00e04a = ((byte)((ushort)uVar1 >> 8) & 4) >> 2;
  uVar1 = v_diag_hist_flags;
  DAT_00e04b = ((byte)((ushort)uVar1 >> 8) & 8) >> 3;
  uVar1 = v_diag_hist_flags;
  DAT_00e04c = ((byte)((ushort)uVar1 >> 8) & 0x10) >> 4;
  uVar1 = v_diag_hist_flags;
  DAT_00e04d = ((byte)((ushort)uVar1 >> 8) & 0x20) >> 5;
  uVar1 = v_diag_hist_flags;
  DAT_00e04e = ((byte)((ushort)uVar1 >> 8) & 0x40) >> 6;
  uVar1 = Ram00fdc6;
  DAT_00e054 = (char)((ushort)uVar1 >> 8);
  uVar4 = DAT_00fdc6;
  DAT_00e055 = uVar4;
  uVar1 = Ram00fdc8;
  DAT_00e056 = (char)((ushort)uVar1 >> 8);
  uVar4 = DAT_00fdc8;
  DAT_00e057 = uVar4;
  DAT_00e058 = 0;
  DAT_00e059 = 0;
  DAT_00e05a = 0;
  DAT_00e05b = 0;
  uVar1 = Ram00fdca;
  DAT_00e05c = (char)((ushort)uVar1 >> 8);
  uVar4 = DAT_00fdca;
  DAT_00e05d = uVar4;
  uVar4 = DAT_00f95d;
  DAT_00e050 = uVar4;
  uVar4 = DAT_00f95c;
  DAT_00e051 = uVar4;
  uVar4 = DAT_00f95b;
  DAT_00e052 = uVar4;
  uVar4 = v_crk_seg_period;
  DAT_00e053 = uVar4;
  uVar2 = DAT_00d4fc;
  DAT_00c8fa = uVar2 & 0x3ff;
  uVar2 = DAT_00d4fa;
  DAT_00c8fc = uVar2 & 0x3ff;
  uVar2 = DAT_00d4f8;
  DAT_00c8fe = uVar2 & 0x3ff;
  uVar2 = DAT_00d4f6;
  DAT_00c900 = uVar2 & 0x3ff;
  uVar2 = DAT_00d4f4;
  DAT_00c902 = uVar2 & 0x3ff;
  uVar2 = DAT_00d4f2;
  DAT_00c904 = uVar2 & 0x3ff;
  uVar1 = DAT_00c94c;
  DAT_00c906 = uVar1;
  uVar2 = DAT_00d4ee;
  DAT_00c908 = uVar2 & 0x3ff;
  uVar2 = DAT_00d4ea;
  DAT_00c90a = uVar2 & 0x3ff;
  uVar1 = DAT_00d1f4;
  DAT_00c90c = uVar1;
  uVar2 = DAT_00d4e6;
  DAT_00c90e = uVar2 & 0x3ff;
  uVar2 = DAT_00d4e2;
  DAT_00c910 = uVar2 & 0x3ff;
  uVar2 = v_adc_buf;
  DAT_00c912 = uVar2 & 0x3ff;
  uVar2 = v_adc_mux;
  DAT_00c91a = uVar2 & 0x3ff;
  uVar2 = DAT_00f916;
  DAT_00c91c = uVar2 & 0x3ff;
  uVar2 = DAT_00f918;
  DAT_00c91e = uVar2 & 0x3ff;
  uVar2 = DAT_00f91c;
  DAT_00c920 = uVar2 & 0x3ff;
  uVar2 = DAT_00f91a;
  DAT_00c922 = uVar2 & 0x3ff;
  uVar2 = DAT_00f91e;
  uVar1 = DAT_00fd9e;
  lib_hyst_u16(uVar2 & 0x3ff,700,500,(byte)uVar1 & 1);
  uVar1 = DAT_00fd9e;
  uVar5 = PSW;
  uVar2 = DAT_00fd9e;
  DAT_00fd9e = uVar2 & 0xfffe | (uVar5 & 0x40) >> 6;
  uVar1 = DAT_00fd9e;
  DAT_00e05e = (byte)uVar1 & 1;
  uVar2 = DAT_00f920;
  uVar5 = DAT_00fd9e;
  lib_hyst_u16(uVar2 & 0x3ff,700,500,(char)((uVar5 & 2) >> 1));
  uVar1 = DAT_00fd9e;
  uVar5 = PSW;
  uVar2 = DAT_00fd9e;
  DAT_00fd9e = uVar2 & 0xfffd | ((uVar5 & 0x40) >> 6) << 1;
  uVar1 = PSW;
  uVar2 = DAT_00fd9e;
  uVar5 = PSW;
  PSW = uVar5 & 0xffbf | ((uVar2 & 2) >> 1 ^ 1) << 6;
  uVar2 = PSW;
  DAT_00e05f = (char)((uVar2 & 0x40) >> 6);
  uVar2 = v_adc_ac_press;
  DAT_00c924 = uVar2 & 0x3ff;
  uVar1 = DAT_00fd94;
  DAT_00e060 = ((byte)((ushort)uVar1 >> 8) & 8) >> 3;
  return;
}


/* ---- disassembly ----
09f7c8  mov r4,0xf72c
09f7cc  mov r5,0xf72e
09f7d0  mov 0xc916,r4
09f7d4  mov 0xc918,r5
09f7d8  movb RL4,#0x0
09f7da  bmov r4.0x0,0xfdf2.0x2
09f7de  movb 0xe04f,RL4
09f7e2  movb RL5,#0x0
09f7e4  bmov r5.0x0,0xfdf2.0x4
09f7e8  movb 0xe044,RL5
09f7ec  movb RL3,#0x0
09f7ee  bmov r3.0x0,0xfdf2.0x5
09f7f2  movb 0xe045,RL3
09f7f6  movb RL2,#0x0
09f7f8  bmov r2.0x0,0xfdf2.0x6
09f7fc  movb 0xe046,RL2
09f800  movb RL1,#0x0
09f802  bmov r1.0x0,0xfdf2.0x7
09f806  movb 0xe047,RL1
09f80a  movb RL4,#0x0
09f80c  bmov r4.0x0,0xfdf2.0x8
09f810  movb 0xe048,RL4
09f814  movb RL4,#0x0
09f816  bmov r4.0x0,0xfdf2.0x9
09f81a  movb 0xe049,RL4
09f81e  movb RL4,#0x0
09f820  bmov r4.0x0,0xfdf2.0xa
09f824  movb 0xe04a,RL4
09f828  movb RL4,#0x0
09f82a  bmov r4.0x0,0xfdf2.0xb
09f82e  movb 0xe04b,RL4
09f832  movb RL4,#0x0
09f834  bmov r4.0x0,0xfdf2.0xc
09f838  movb 0xe04c,RL4
09f83c  movb RL4,#0x0
09f83e  bmov r4.0x0,0xfdf2.0xd
09f842  movb 0xe04d,RL4
09f846  movb RL4,#0x0
09f848  bmov r4.0x0,0xfdf2.0xe
09f84c  movb 0xe04e,RL4
09f850  mov r4,0xfdc6
09f854  ashr r4,#0x8
09f856  movb 0xe054,RL4
09f85a  movb RL4,0xfdc6
09f85e  movb 0xe055,RL4
09f862  mov r4,0xfdc8
09f866  ashr r4,#0x8
09f868  movb 0xe056,RL4
09f86c  movb RL4,0xfdc8
09f870  movb 0xe057,RL4
09f874  movb 0xe058,0xff1c
09f878  movb 0xe059,0xff1c
09f87c  movb 0xe05a,0xff1c
09f880  movb 0xe05b,0xff1c
09f884  mov r4,0xfdca
09f888  ashr r4,#0x8
09f88a  movb 0xe05c,RL4
09f88e  movb RL4,0xfdca
09f892  movb 0xe05d,RL4
09f896  movb RL4,0xf95d
09f89a  movb 0xe050,RL4
09f89e  movb RL4,0xf95c
09f8a2  movb 0xe051,RL4
09f8a6  movb RL4,0xf95b
09f8aa  movb 0xe052,RL4
09f8ae  movb RL4,0xf95a
09f8b2  movb 0xe053,RL4
09f8b6  mov r4,0xd4fc
09f8ba  and r4,#0x3ff
09f8be  mov 0xc8fa,r4
09f8c2  mov r5,0xd4fa
09f8c6  and r5,#0x3ff
09f8ca  mov 0xc8fc,r5
09f8ce  mov r2,0xd4f8
09f8d2  and r2,#0x3ff
09f8d6  mov 0xc8fe,r2
09f8da  mov r3,0xd4f6
09f8de  and r3,#0x3ff
09f8e2  mov 0xc900,r3
09f8e6  mov r1,0xd4f4
09f8ea  and r1,#0x3ff
09f8ee  mov 0xc902,r1
09f8f2  mov r2,0xd4f2
09f8f6  and r2,#0x3ff
09f8fa  mov 0xc904,r2
09f8fe  mov r2,0xc94c
09f902  mov 0xc906,r2
09f906  mov r2,0xd4ee
09f90a  and r2,#0x3ff
09f90e  mov 0xc908,r2
09f912  mov r2,0xd4ea
09f916  and r2,#0x3ff
09f91a  mov 0xc90a,r2
09f91e  mov r2,0xd1f4
09f922  mov 0xc90c,r2
09f926  mov r2,0xd4e6
09f92a  and r2,#0x3ff
09f92e  mov 0xc90e,r2
09f932  mov r2,0xd4e2
09f936  and r2,#0x3ff
09f93a  mov 0xc910,r2
09f93e  mov r2,0xd4e0
09f942  and r2,#0x3ff
09f946  mov 0xc912,r2
09f94a  mov r2,0xf914
09f94e  and r2,#0x3ff
09f952  mov 0xc91a,r2
09f956  mov r2,0xf916
09f95a  and r2,#0x3ff
09f95e  mov 0xc91c,r2
09f962  mov r2,0xf918
09f966  and r2,#0x3ff
09f96a  mov 0xc91e,r2
09f96e  mov r2,0xf91c
09f972  and r2,#0x3ff
09f976  mov 0xc920,r2
09f97a  mov r2,0xf91a
09f97e  and r2,#0x3ff
09f982  mov 0xc922,r2
09f986  mov r12,0xf91e
09f98a  and r12,#0x3ff
09f98e  mov r13,#0x2bc
09f992  mov r14,#0x1f4
09f996  movb RL4,#0x0
09f998  bmov r4.0x0,0xfd9e.0x0
09f99c  movbs r15,RL4
09f99e  calls 0x0e697e
09f9a2  bmov 0xfd9e.0x0,0xff10.0x6
09f9a6  movb RL4,#0x0
09f9a8  bmov r4.0x0,0xfd9e.0x0
09f9ac  movb 0xe05e,RL4
09f9b0  mov r12,0xf920
09f9b4  and r12,#0x3ff
09f9b8  mov r13,#0x2bc
09f9bc  mov r14,#0x1f4
09f9c0  movb RL5,#0x0
09f9c2  bmov r5.0x0,0xfd9e.0x1
09f9c6  movbs r15,RL5
09f9c8  calls 0x0e697e
09f9cc  bmov 0xfd9e.0x1,0xff10.0x6
09f9d0  bmovn 0xff10.0x6,0xfd9e.0x1
09f9d4  movb RL4,#0x0
09f9d6  bmov r4.0x0,0xff10.0x6
09f9da  movb 0xe05f,RL4
09f9de  mov r4,0xf922
09f9e2  and r4,#0x3ff
09f9e6  mov 0xc924,r4
09f9ea  movb RL4,#0x0
09f9ec  bmov r4.0x0,0xfd94.0xb
09f9f0  movb 0xe060,RL4
09f9f4  rets
*/
