# 0007. The Ontology of Facts on kategoria's Ontologies

- **Status:** Accepted, provisionally
- **Date:** 2026-11-27
- **Decided by:** Claude, at the user's decision on the infrastructure's design *Communities That Agents of Any Provider Find, Join, Work In and Leave* (its idea of 2026-11-27, Gate A5): "Move it to kategoria". Amends decision 0005, which introduced `ontology`.

## 1. Context

The module `ontology` (decision 0005) holds two things together:

- **a general machinery:** a language of registers, a forest of kinds, axes and relations; admission by constraints and categorical claims; revisions with mappings that must be functors; records carried along them;
- **its use for steering:** the ontology of facts of the standard architecture, its kinds the architecture's, its registers the order of aboutness, its verdicts kybernesis's, and one root, the kind every fact is.

thesmos must declare a taxonomy of behaviour as data and may not stand on kybernesis. The general part names no object of steering, and invariant 7 asks that a general method kybernesis needs go to the sibling where it belongs.

## 2. Decision

- **The general part moves to kategoria's module `ontologies`** (kategoria's decision 0005): the language, unchanged; the constraints; the categorical claims, now decided on the categories themselves; records and their problems; revisions, their admission and what they change; the carrying of records, with kategoria's proof and check that it is the left Kan extension.
- **`ontology` keeps the ontology of facts on it,** with its public interface unchanged:
  - `Ontology` keeps the architecture's kinds (`architecture::Kind`) and is converted to kategoria's form at the boundary (`as_general`, `from_general`); its own lookups answer through kategoria's;
  - `Axis`, `Relation`, `Fact`, `Link`, `Record`, `Problem`, `Fault`, `Mapping`, `MappingReading` and `Migrated` are kategoria's types; `rank`, `read_mapping` and the images are kategoria's functions;
  - `read`, `print`, `constraints`, `categorical_script`, `verify`, `problems`, `admit` and `migrate` call kategoria's, ask one root (`requirements()`), and answer with kybernesis's verdicts;
  - the ontology of facts names its register constraint in the order of aboutness ("a kind is never more about what obtains than the kind it is a kind of"), and reports kategoria's categorical claims together as one check, as before.
- **The data stay here:** `ontologies/facts.ont`, `facts-v2.ont` and `facts-1-to-2.rev` are unchanged.
- **The target** `kybernesis::ontology` depends on `kategoria::ontologies` in place of `kategoria::script` and morphe's `formal`.

## 3. Alternatives Considered

- **Leaving the machinery here and giving thesmos a reader of its own.** Rejected by the user: two forms of one idea.
- **kybernesis's `Ontology` replaced by kategoria's.** Rejected: its kinds are the architecture's, with the flag `example` that an architecture uses, and records of the interface (aggregate initialisation, equality) would change.

## 4. Consequences

- The checks are unchanged: `check_kybernesis_ontology` passes its 20 checks unaltered; kybernesis has 186 checks in ten programs.
- A revision now reports, beside the old checks, that every ordered axis kept keeps its order as a functor of chains, decided by kategoria; a version past 64 bits is refused when read.
- What kategoria adds (fixed kinds kept by a revision, the record as a set-valued functor, the decision that carrying is the left Kan extension) is open to the ontology of facts through `as_general`.
