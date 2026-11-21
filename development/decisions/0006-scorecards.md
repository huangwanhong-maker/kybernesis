# 0006. Scorecards: Declared Schemes Scored on Ordinal Levels

- **Status:** Accepted, provisionally (2026-11-22).
- **Date:** 2026-11-22
- **Decided by:** Claude, at the infrastructure's word to build what its survey of steering cities found lacking (*Evidence, methods and actions for steering cities*, §4.1, first priority: "ordinal evaluation spaces and declared-scheme scorecards ... aggregation that respects scale type ... each score's justification kept as its trace").

## 1. Context

Cities and governments are assessed by scorecards: statements scored on ordinal levels and aggregated, resilience scorecards and assessments of public financial management among them. The usual failure is arithmetic on ordinal levels, a mean of scores that a re-coding of the levels would reverse. The kernel already held scales and decided whether a statement about values is meaningful on them (decision 0002); no module held a scheme, its scores, their evidence and their aggregation.

## 2. Decision

`scorecards/scorecards.hpp`:

- `Scheme`: levels lowest first; statements; nodes aggregating statements or nodes in a tree under a root (each part aggregated once; a cycle exactly when the root has a parent), each by a declared `Rule`:
  - `weakest_link`, with a "+" when declared and another part is higher (the form of PEFA's M1);
  - `conversion`, a table the scheme declares from the multiset of levels (the form of M2; the table is data);
  - `median`, the lower median;
  - `threshold`, the first declared condition "L when at least k parts at M or above" that holds;
  - `profile`, the counts at each level;
  - `interval_mean`, only with numbers declared for the levels, marked as assuming equal spacing;
- `Card` and `Score`: a level, not applicable (left out everywhere) or not rated (left out where the node declares so, the node otherwise not rated), with evidence and an assessor;
- `score` → each node's result with the parts that decided it and why; the scores without evidence; the statements not scored;
- `compare` (by order alone, and for an interval mean the kernel's verdict on whether its change is meaningful); `agreement` (Krippendorff's ordinal α, nomos); `weaknesses` (the statements at or below a level, with their evidence: what a programme may take as needs).

kybernesis now declares nomos's `measurement` among the modules it uses (nomos was already a sibling).

## 3. Alternatives Considered

- **Published schemes in the code.** A scheme's levels, statements and tables are its publisher's and change between editions; they are data a caller declares, as the M2 table is.
- **A refusal of the interval mean.** Some published schemes do average their levels. The mean is computed when the scheme declares the numbers, marked, and every comparison of it is judged against the ordinal scale.

## 4. Consequences

`check_kybernesis_scorecards` (24 checks), on invented schemes:

- the weakest link of B, C and A giving C+; a table giving B+ for A and B, and refusing a combination it lacks; the lower median of D, C, A, A giving C;
- a threshold rule giving C to two As and two Ds; a profile; not applicable left out and not rated leaving a node unrated unless it declares otherwise;
- an interval mean's rise from 1.5 to 2 reversed by x ↦ x³ and so not meaningful, where the median's rise from D to B is;
- comparisons by order; α equal to nomos's on the same codes; weaknesses with their evidence; schemes naming what they lack refused.

186 checks in ten programs.
