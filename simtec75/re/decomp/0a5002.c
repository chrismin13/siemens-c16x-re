// mon_reaction_init @ 0a5002  (62 bytes)

/* WARNING: Removing unreachable block (ram,0x0a502e) */
/* WARNING: Removing unreachable block (ram,0x0a5016) */
/* WARNING: Removing unreachable block (ram,0x0a500a) */
/* WARNING: Removing unreachable block (ram,0x0a5022) */
/* WARNING: Removing unreachable block (ram,0x0a503a) */
/* clears reaction bits 0xFD20.11-.14 and 0xFD94.8 with complements in 0xFDFA.1-.5 */

void mon_reaction_init(void)

{
  v_mon_faults_a = v_mon_faults_a & 0x87ff;
  v_mon_faults_cpl = v_mon_faults_cpl | 0x3e;
  v_mon_status = v_mon_status & 0xfeff;
  return;
}


/* ---- disassembly ----
0a5002  bclr 0xfd20.0xb
0a5004  bset 0xfdfa.0x1
0a5006  jnb 0xfd20.0xb,0x0a500e
0a500a  bset 0xfd94.0x7
0a500c  bclr 0xfdfe.0xb
0a500e  LAB_0a500e: bclr 0xfd20.0xc
0a5010  bset 0xfdfa.0x3
0a5012  jnb 0xfd20.0xc,0x0a501a
0a5016  bset 0xfd94.0x7
0a5018  bclr 0xfdfe.0xb
0a501a  LAB_0a501a: bclr 0xfd20.0xd
0a501c  bset 0xfdfa.0x4
0a501e  jnb 0xfd20.0xd,0x0a5026
0a5022  bset 0xfd94.0x7
0a5024  bclr 0xfdfe.0xb
0a5026  LAB_0a5026: bclr 0xfd94.0x8
0a5028  bset 0xfdfa.0x2
0a502a  jnb 0xfd94.0x8,0x0a5032
0a502e  bset 0xfd94.0x7
0a5030  bclr 0xfdfe.0xb
0a5032  LAB_0a5032: bclr 0xfd20.0xe
0a5034  bset 0xfdfa.0x5
0a5036  jnb 0xfd20.0xe,0x0a503e
0a503a  bset 0xfd94.0x7
0a503c  bclr 0xfdfe.0xb
0a503e  LAB_0a503e: rets
*/
