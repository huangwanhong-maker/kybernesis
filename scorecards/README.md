# scorecards: Declared Schemes Scored on Ordinal Levels

*Status: draft ([decision 0006](../development/decisions/0006-scorecards.md)).*

## 1. Concepts

A scorecard is a scheme of statements scored on ordinal levels and aggregated by declared rules. Ordinal levels carry order and nothing more, so an aggregation is meaningful only when no strictly increasing re-coding of the levels changes its result's order (the kernel's scales, decision 0002). The weakest link, a conversion table, the lower median, threshold rules and profiles are; a mean of levels is not, unless the scheme declares numbers for its levels and accepts that it assumes them equally spaced, and then every comparison of the mean is judged against the ordinal scale. Each score keeps the evidence it rests on and who scored it.

## 2. Content

| Header | Content |
|---|---|
| `scorecards.hpp` | `Level`, `Statement`, `Node` with its `Rule` (`weakest_link` with an optional "+", `conversion`, `median`, `threshold`, `profile`, `interval_mean`), `Scheme`; `Evidence`, `Score` (a level, `NA` or `NR`), `Card`; `validate`; `score` → `Scored` (each node's `NodeResult` with the parts that decided it and why, the scores without evidence, the statements not scored); `compare` → `Change` by order, with the meaningfulness of an interval mean's change; `agreement` (Krippendorff's ordinal α, nomos); `weaknesses` |

## 3. Checks

`check_kybernesis_scorecards` (24): the weakest link with its "+"; a declared table and the refusal of a combination it lacks; the lower median; a non-compensatory threshold; a profile; not applicable and not rated; scores without evidence named; an interval mean marked, its change reversed by x ↦ x³ and found not meaningful where the median's is; comparisons by order; α against nomos; weaknesses with their evidence; schemes naming what they lack refused.

## 4. Dependencies

`kernel` (scales and meaningfulness); nomos `measurement` (the agreement of coders).

## 5. References

- Roberts, F. S. (1979), *Measurement Theory with Applications to Decisionmaking, Utility, and the Social Sciences*, Addison-Wesley.
- Stevens, S. S. (1946), On the theory of scales of measurement, *Science* 103, 677–680.
- PEFA Secretariat (2016), *Framework for Assessing Public Financial Management* (the forms of methods M1 and M2).
- Krippendorff, K. (2004), *Content Analysis*, 2nd ed., Sage (α).
