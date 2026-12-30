// sys_vid_config_decode @ 0db2d6  (686 bytes)

/* decodes VID (if 0xFD88.2&.3) or cal defaults (0xF18A4..B3, 0xF22DA..E1) into axle ratio 0xE4F4,
   tyre rev/VSS factor 0xE4F2, VSS source 0xE38E, cruise/AT/fan config bytes 0xE38A..0xE39B */

void sys_vid_config_decode(void)

{
  byte bVar1;
  undefined1 uVar2;
  char cVar3;
  ushort uVar4;
  ushort uVar5;
  undefined2 uVar6;
  
  DAT_00e4f6 = DAT_0f006a;
  DAT_00e391 = DAT_0f0068;
  uVar4 = v_vid_o2_flags;
  if ((((uVar4 & 4) == 0) || (uVar4 = v_vid_o2_flags, (uVar4 & 8) == 0)) || (c_vid_enable == '\0'))
  {
    if ((ushort)&DAT_0f18ff < DAT_0f18ac) {
      DAT_00e4f8 = 0xffff;
    }
    else {
      uVar6 = lib_rt_div_u32();
      DAT_00e4f8 = uVar6;
    }
  }
  else {
    DAT_00e4f8 = DAT_0f006c;
  }
  DAT_00e393 = DAT_0f006f;
  DAT_00e394 = DAT_0f0070;
  DAT_00e395 = DAT_0f0071;
  DAT_00e398 = DAT_0f009b & 0xf;
  DAT_00e399 = DAT_0f009c & 7;
  DAT_00e39a = DAT_0f0066;
  DAT_00e39b = DAT_0f0067;
  DAT_00e38d = DAT_0f00d0;
  uVar4 = v_vid_o2_flags;
  if ((uVar4 & 4) == 0) {
    DAT_00e396 = DAT_0f18a9;
    DAT_00e397 = DAT_0f18aa;
    v_vid_vss_rev_fac = c_vid_def_vss_rev_fac;
    v_vid_axle_ratio = c_vid_def_axle_ratio;
    DAT_00e38c = DAT_0f22da;
    DAT_00e38a = DAT_0f18a8;
    DAT_00e38b = DAT_0f18ab;
    uVar5 = PSW;
    uVar4 = v_vid_o2_flags;
    v_vid_o2_flags = uVar4 & 0xffdf | ((uVar5 & 8) >> 3 ^ 1) << 5;
    DAT_00e38c = DAT_0f22da;
    v_vid_vss_src = c_vid_def_vss_src;
    DAT_00e38f = DAT_0f22dc;
    DAT_00e390 = DAT_0f22db;
  }
  else {
    uVar4 = v_vid_o2_flags;
    if ((uVar4 & 8) == 0) {
      DAT_00e396 = DAT_0f18b1;
      DAT_00e397 = DAT_0f18b2;
      v_vid_vss_rev_fac = DAT_0f18ae;
      v_vid_axle_ratio = DAT_0f18ac;
      DAT_00e38a = DAT_0f18b0;
      DAT_00e38b = DAT_0f18b3;
      uVar5 = PSW;
      uVar4 = v_vid_o2_flags;
      v_vid_o2_flags = uVar4 & 0xffdf | ((uVar5 & 8) >> 3 ^ 1) << 5;
      DAT_00e38c = DAT_0f22de;
      v_vid_vss_src = DAT_0f22e1;
      DAT_00e38f = DAT_0f22e0;
      DAT_00e390 = DAT_0f22df;
    }
    else {
      uVar2 = DAT_00e39a;
      DAT_00e396 = uVar2;
      uVar2 = DAT_00e39b;
      DAT_00e397 = uVar2;
      uVar6 = DAT_00e4f6;
      uVar6 = lib_muldiv_u16_rnd_sat(uVar6,PTR_DAT_0f2222._0_2_,0x51e);
      v_vid_vss_rev_fac = uVar6;
      uVar4 = DAT_00e4f8;
      v_vid_axle_ratio = uVar4 / 10;
      if ((DAT_0f006f & 8) == 8) {
        bVar1 = DAT_00e38a;
        DAT_00e38a = bVar1 | 1;
        bVar1 = DAT_00e38a;
        DAT_00e38a = bVar1 & 0xfd;
      }
      else {
        bVar1 = DAT_00e38a;
        DAT_00e38a = bVar1 | 2;
        bVar1 = DAT_00e38a;
        DAT_00e38a = bVar1 | 0x80;
        bVar1 = DAT_00e38a;
        DAT_00e38a = bVar1 & 0xfe;
      }
      if ((DAT_0f006f & 1) == 1) {
        uVar4 = v_vid_o2_flags;
        v_vid_o2_flags = uVar4 & 0xffdf;
      }
      else {
        uVar4 = v_vid_o2_flags;
        v_vid_o2_flags = uVar4 | 0x20;
      }
      if ((DAT_0f006f & 2) == 2) {
        bVar1 = DAT_00e38b;
        DAT_00e38b = bVar1 & 0xfc;
      }
      else {
        bVar1 = DAT_00e38b;
        DAT_00e38b = bVar1 | 1;
      }
      cVar3 = DAT_00e394;
      if (cVar3 == DAT_0f17e8) {
        DAT_00e38c = 0;
      }
      else {
        cVar3 = DAT_00e394;
        if (cVar3 == DAT_0f17e9) {
          DAT_00e38c = 1;
        }
        else {
          cVar3 = DAT_00e394;
          if (cVar3 == DAT_0f17ea) {
            DAT_00e38c = 2;
          }
          else {
            DAT_00e38c = 0;
          }
        }
      }
      cVar3 = DAT_00e395;
      if (cVar3 == 'A') {
        v_vid_vss_src = 1;
      }
      else {
        cVar3 = DAT_00e395;
        if (cVar3 == 'C') {
          v_vid_vss_src = 3;
        }
        else {
          cVar3 = DAT_00e395;
          if (cVar3 == 'D') {
            v_vid_vss_src = 4;
          }
        }
      }
      uVar2 = DAT_00e398;
      DAT_00e38f = uVar2;
      uVar2 = DAT_00e399;
      DAT_00e390 = uVar2;
    }
  }
  cVar3 = DAT_00e396;
  if ((cVar3 == 'A') || (cVar3 = DAT_00e397, cVar3 == 'N')) {
    uVar4 = v_vid_o2_flags;
    v_vid_o2_flags = uVar4 | 0x40;
  }
  else {
    uVar4 = v_vid_o2_flags;
    v_vid_o2_flags = uVar4 & 0xffbf;
  }
  uVar2 = DAT_00e38d;
  DAT_00e39c = uVar2;
  return;
}


/* ---- disassembly ----
0db2d6  mov [-r0],r9
0db2d8  mov r9,#0x6a
0db2dc  mov 0xe4f6,[r9]
0db2e0  movb RL4,0x68
0db2e4  movb 0xe391,RL4
0db2e8  mov r9,#0x6c
0db2ec  jnb 0xfd88.0x2,0x0db302
0db2f0  jnb 0xfd88.0x3,0x0db302
0db2f4  movb RL5,0x225c
0db2f8  cmpb RL5,#0x0
0db2fa  jmpr cc_EQ,0x0db302
0db2fc  mov 0xe4f8,[r9]
0db300  jmpr cc_UC,0x0db330
0db302  LAB_0db302: mov r4,0x18ac
0db306  cmp r4,#0x18ff
0db30a  jmpr cc_ULE,0x0db312
0db30c  mov 0xe4f8,0xff1e
0db310  jmpr cc_UC,0x0db330
0db312  LAB_0db312: mov r4,0x18ac
0db316  mov r5,#0x0
0db318  mov r2,r4
0db31a  shl r4,#0xa
0db31c  shl r5,#0xa
0db31e  shr r2,#0x6
0db320  or r5,r2
0db322  mov r10,#0x64
0db326  mov r11,#0x0
0db328  calls 0x0df670
0db32c  mov 0xe4f8,r4
0db330  LAB_0db330: movb RL4,0x6f
0db334  movb 0xe393,RL4
0db338  movb RL5,0x70
0db33c  movb 0xe394,RL5
0db340  movb RL3,0x71
0db344  movb 0xe395,RL3
0db348  movb RL2,0x9b
0db34c  andb RL2,#0xf
0db350  movb 0xe398,RL2
0db354  movb RL1,0x9c
0db358  andb RL1,#0x7
0db35a  movb 0xe399,RL1
0db35e  movb RL4,0x66
0db362  movb 0xe39a,RL4
0db366  movb RL4,0x67
0db36a  movb 0xe39b,RL4
0db36e  movb RL4,0xd0
0db372  movb 0xe38d,RL4
0db376  jb 0xfd88.0x2,0x0db37e
0db37a  jmpa cc_UC,0x0db4fc
0db37e  LAB_0db37e: jb 0xfd88.0x3,0x0db386
0db382  jmpa cc_UC,0x0db4a0
0db386  LAB_0db386: movb RL4,0xe39a
0db38a  movb 0xe396,RL4
0db38e  movb RL4,0xe39b
0db392  movb 0xe397,RL4
0db396  mov r12,0xe4f6
0db39a  mov r13,0x2222
0db39e  mov r14,#0x51e
0db3a2  calls 0x098794
0db3a6  mov 0xe4f2,r4
0db3aa  mov r5,#0xa
0db3ac  mov r10,0xe4f8
0db3b0  mov r11,#0x0
0db3b2  mov 0xfe0c,r11
0db3b6  mov 0xfe0e,r10
0db3ba  divlu r5
0db3bc  mov r5,0xfe0e
0db3c0  mov 0xe4f4,r5
0db3c4  movbz r2,0x6f
0db3c8  and r2,#0x8
0db3cc  cmp r2,#0x8
0db3d0  jmpr cc_NE,0x0db3e2
0db3d2  movb RL4,#0x1
0db3d4  orb 0xe38a,RL4
0db3d8  movb RL4,#0xfd
0db3dc  andb 0xe38a,RL4
0db3e0  jmpr cc_UC,0x0db3f8
0db3e2  LAB_0db3e2: movb RL4,#0x2
0db3e4  orb 0xe38a,RL4
0db3e8  movb RL4,#0x80
0db3ec  orb 0xe38a,RL4
0db3f0  movb RL4,#0xfe
0db3f4  andb 0xe38a,RL4
0db3f8  LAB_0db3f8: movbz r4,0x6f
0db3fc  and r4,#0x1
0db3fe  cmp r4,#0x1
0db400  jmpr cc_NE,0x0db406
0db402  bclr 0xfd88.0x5
0db404  jmpr cc_UC,0x0db408
0db406  LAB_0db406: bset 0xfd88.0x5
0db408  LAB_0db408: movbz r4,0x6f
0db40c  and r4,#0x2
0db40e  cmp r4,#0x2
0db410  jmpr cc_NE,0x0db41c
0db412  movb RL4,#0xfc
0db416  andb 0xe38b,RL4
0db41a  jmpr cc_UC,0x0db422
0db41c  LAB_0db41c: movb RL4,#0x1
0db41e  orb 0xe38b,RL4
0db422  LAB_0db422: movb RL4,0xe394
0db426  cmpb RL4,0x17e8
0db42a  jmpr cc_NE,0x0db432
0db42c  movb 0xe38c,0xff1c
0db430  jmpr cc_UC,0x0db45a
0db432  LAB_0db432: movb RL4,0xe394
0db436  cmpb RL4,0x17e9
0db43a  jmpr cc_NE,0x0db444
0db43c  movb RL5,#0x1
0db43e  movb 0xe38c,RL5
0db442  jmpr cc_UC,0x0db45a
0db444  LAB_0db444: movb RL4,0xe394
0db448  cmpb RL4,0x17ea
0db44c  jmpr cc_NE,0x0db456
0db44e  movb RL5,#0x2
0db450  movb 0xe38c,RL5
0db454  jmpr cc_UC,0x0db45a
0db456  LAB_0db456: movb 0xe38c,0xff1c
0db45a  LAB_0db45a: movb RL4,0xe395
0db45e  cmpb RL4,#0x41
0db462  jmpr cc_NE,0x0db46c
0db464  movb RL5,#0x1
0db466  movb 0xe38e,RL5
0db46a  jmpr cc_UC,0x0db48e
0db46c  LAB_0db46c: movb RL4,0xe395
0db470  cmpb RL4,#0x43
0db474  jmpr cc_NE,0x0db47e
0db476  movb RL5,#0x3
0db478  movb 0xe38e,RL5
0db47c  jmpr cc_UC,0x0db48e
0db47e  LAB_0db47e: movb RL4,0xe395
0db482  cmpb RL4,#0x44
0db486  jmpr cc_NE,0x0db48e
0db488  movb RL5,#0x4
0db48a  movb 0xe38e,RL5
0db48e  LAB_0db48e: movb RL4,0xe398
0db492  movb 0xe38f,RL4
0db496  movb RL5,0xe399
0db49a  movb 0xe390,RL5
0db49e  jmpr cc_UC,0x0db55e
0db4a0  LAB_0db4a0: movb RL4,0x18b1
0db4a4  movb 0xe396,RL4
0db4a8  movb RL5,0x18b2
0db4ac  movb 0xe397,RL5
0db4b0  mov r4,0x18ae
0db4b4  mov 0xe4f2,r4
0db4b8  mov r5,0x18ac
0db4bc  mov 0xe4f4,r5
0db4c0  movb RL4,0x18b0
0db4c4  movb 0xe38a,RL4
0db4c8  movb RL5,0x18b3
0db4cc  movb 0xe38b,RL5
0db4d0  movb RL3,0x223d
0db4d4  cmpb RL3,#0x0
0db4d6  bmovn 0xfd88.0x5,0xff10.0x3
0db4da  movb RL2,0x22de
0db4de  movb 0xe38c,RL2
0db4e2  movb RL1,0x22e1
0db4e6  movb 0xe38e,RL1
0db4ea  movb RL4,0x22e0
0db4ee  movb 0xe38f,RL4
0db4f2  movb RL4,0x22df
0db4f6  movb 0xe390,RL4
0db4fa  jmpr cc_UC,0x0db55e
0db4fc  LAB_0db4fc: movb RL4,0x18a9
0db500  movb 0xe396,RL4
0db504  movb RL5,0x18aa
0db508  movb 0xe397,RL5
0db50c  mov r4,0x18a6
0db510  mov 0xe4f2,r4
0db514  mov r5,0x18a4
0db518  mov 0xe4f4,r5
0db51c  movb RL4,0x22da
0db520  movb 0xe38c,RL4
0db524  movb RL5,0x18a8
0db528  movb 0xe38a,RL5
0db52c  movb RL3,0x18ab
0db530  movb 0xe38b,RL3
0db534  movb RL2,0x223b
0db538  cmpb RL2,#0x0
0db53a  bmovn 0xfd88.0x5,0xff10.0x3
0db53e  movb RL1,0x22da
0db542  movb 0xe38c,RL1
0db546  movb RL4,0x22dd
0db54a  movb 0xe38e,RL4
0db54e  movb RL4,0x22dc
0db552  movb 0xe38f,RL4
0db556  movb RL4,0x22db
0db55a  movb 0xe390,RL4
0db55e  LAB_0db55e: movb RL4,0xe396
0db562  cmpb RL4,#0x41
0db566  jmpr cc_EQ,0x0db572
0db568  movb RL5,0xe397
0db56c  cmpb RL5,#0x4e
0db570  jmpr cc_NE,0x0db576
0db572  LAB_0db572: bset 0xfd88.0x6
0db574  jmpr cc_UC,0x0db578
0db576  LAB_0db576: bclr 0xfd88.0x6
0db578  LAB_0db578: movb RL4,0xe38d
0db57c  movb 0xe39c,RL4
0db580  mov r9,[r0+]
0db582  rets
*/
