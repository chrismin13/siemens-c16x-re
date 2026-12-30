// lam_postcat_crank_init @ 0c50fc  (44 bytes)

/* Crank init (0c4aea): reloads post-cat limit 0xCE98 from 0x9331C(0xCF78), seeds 0xCE96 = 0xCE8A =
   0xCE88, clears 0xCE84.0/0xFDB2.0 */

void lam_postcat_crank_init(void)

{
  ushort uVar1;
  undefined1 uVar2;
  undefined2 uVar3;
  
  uVar2 = DAT_00cf78;
  uVar3 = lib_map1d_u16_x8(0x731c,uVar2);
  DAT_00ce98 = uVar3;
  uVar3 = v_lam_postcat_trim_lt;
  DAT_00ce96 = uVar3;
  uVar3 = v_lam_postcat_trim_lt;
  v_lam_postcat_trim = uVar3;
  uVar1 = DAT_00ce84;
  DAT_00ce84 = uVar1 & 0xfffe;
  uVar1 = v_lam_sw_flags;
  v_lam_sw_flags = uVar1 & 0xfffe;
  return;
}


/* ---- disassembly ----
0c50fc  mov r12,#0x731c
0c5100  movbz r13,0xcf78
0c5104  calls 0x09808a
0c5108  mov 0xce98,r4
0c510c  mov r5,0xce88
0c5110  mov 0xce96,r5
0c5114  mov r2,0xce88
0c5118  mov 0xce8a,r2
0c511c  mov r3,#0xfffe
0c5120  and 0xce84,r3
0c5124  bclr 0xfdb2.0x0
0c5126  rets
*/
