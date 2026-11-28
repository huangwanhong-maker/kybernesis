// The ontology of facts as data: what kinds of fact there are, and how a fact is described, declared, revised and admitted
// (decision 0005), on kategoria's ontologies (decision 0007).
//
// A fixed taxonomy of facts serves one domain well until the next needs another kind, another axis, another relation. As the
// architecture of the loop is data (architecture/), so is the ontology of facts: a script declares it, constraints and categorical
// claims admit it, records of facts are checked against it, and a revision is admitted with a mapping from the old to the new,
// along which records are carried and what does not survive the carrying is said by name.
//
//   registers      the order of aboutness, lowest first (Manifestational < Relational < Ontological in the user's framework);
//   kinds          a forest of kinds, each a kind of its parent, each in a register (inherited unless stated); a kind is never
//                  more about what obtains than the kind it is a kind of;
//   axes           ways a fact of a kind is described: nominal (a set of values) or ordered (values in an order); an axis
//                  applies to some kinds and everything beneath them, and may be required for some of them;
//   relations      typed by the kinds of their ends: a link between two facts names a relation whose ends contain the facts'
//                  kinds.
//
// The language, its reading and printing, the constraints, the categorical claims, records, revisions and the carrying of records
// are kategoria's (kategoria/ontologies, its decision 0005), general and naming no object of steering; this header keeps the
// ontology of facts on them: its kinds are the architecture's (architecture::Kind), its verdicts kybernesis's (kernel::Check), its
// registers the order of aboutness, and an ontology of facts has one root (kategoria's requirement one_root). The language:
//
//   ontology <Name> version <Integer>
//   registers <R> < <R> < ...
//   kind <Name> [under <Parent>] [in <Register>]
//   axis <name> : <value>, <value>, ...                 nominal
//   ordered axis <name> : <value> < <value> < ...       ordered, lowest first
//   applies <axis> to <Kind>, <Kind>, ...
//   requires <axis> for <Kind>, <Kind>, ...
//   relation <name> : <Kind> -> <Kind>
//
// A revision is a second ontology and a mapping, written:
//
//   revision <Name> from <Integer> to <Integer>
//   map kind <Old> -> <New>
//   map value <axis> <old> -> <new>
//   map relation <old> -> <new>
//   drop relation <old>
//
// Names that are the same in both need no mapping. The revision is admitted when both ontologies are, every old kind, value and
// relation has an image, the map of kinds is a functor of the kinds' orders (decided by kategoria) that keeps each kind's
// register, the map of an ordered axis keeps its order (a functor of its chains, decided by kategoria), and each relation's image
// contains the images of its ends. A record is carried by relabelling (the left Kan extension of the record, a set-valued functor
// on the old kinds, along the functor; kategoria's Proposition 9.10): kinds and values mapped, axes the new ontology does not keep
// for a kind dropped and said, links whose relation is dropped said; the carried record is then checked against the new ontology,
// and what it lacks (a newly required axis) is named.
#pragma once

#include <kybernesis/architecture/model.hpp>
#include <kybernesis/kernel/verdicts.hpp>

#include <kategoria/ontologies/ontologies.hpp>

#include <string>
#include <string_view>
#include <vector>

namespace kybernesis::ontology {

namespace general = ::kategoria::ontologies;

using architecture::Kind;
using kernel::Check;
using kernel::Verdict;

using general::Axis;
using general::Fact;
using general::Fault;
using general::image_kind;
using general::image_relation;
using general::image_value;
using general::Link;
using general::Mapping;
using general::MappingReading;
using general::Migrated;
using general::Problem;
using general::rank;
using general::read_mapping;
using general::Record;
using general::Relation;

struct Ontology {
  std::string name;
  long version = 0;
  std::vector<std::string> registers;
  std::vector<Kind> kinds;
  std::vector<Axis> axes;
  std::vector<Relation> relations;
  bool operator==(const Ontology&) const = default;

  const Kind* kind(const std::string& n) const {
    for (const auto& k : kinds)
      if (k.name == n) return &k;
    return nullptr;
  }
  const Axis* axis(const std::string& n) const {
    for (const auto& a : axes)
      if (a.name == n) return &a;
    return nullptr;
  }
  const Relation* relation(const std::string& n) const {
    for (const auto& r : relations)
      if (r.name == n) return &r;
    return nullptr;
  }
  // These answer as kategoria's ontology does (they read the same declaration through it).
  std::string register_of(const std::string& n) const;
  long register_index(const std::string& r) const;
  bool beneath(const std::string& n, const std::string& ancestor) const;
  bool applies(const Axis& a, const std::string& k) const;
  bool required(const Axis& a, const std::string& k) const;
};

// ---- The ontology of facts and kategoria's general form ----------------------------------------------------------------------------

// The same declaration in kategoria's form (an architecture kind's flag `example` has no place there, and an ontology of facts
// declares none).
inline general::Ontology as_general(const Ontology& o) {
  general::Ontology g;
  g.name = o.name, g.version = o.version, g.registers = o.registers, g.axes = o.axes, g.relations = o.relations;
  for (const auto& k : o.kinds) g.kinds.push_back({k.name, k.parent, k.register_});
  return g;
}

inline Ontology from_general(const general::Ontology& g) {
  Ontology o;
  o.name = g.name, o.version = g.version, o.registers = g.registers, o.axes = g.axes, o.relations = g.relations;
  for (const auto& k : g.kinds) o.kinds.push_back({k.name, k.parent, k.register_, false});
  return o;
}

inline std::string Ontology::register_of(const std::string& n) const { return as_general(*this).register_of(n); }
inline long Ontology::register_index(const std::string& r) const { return as_general(*this).register_index(r); }
inline bool Ontology::beneath(const std::string& n, const std::string& ancestor) const { return as_general(*this).beneath(n, ancestor); }
inline bool Ontology::applies(const Axis& a, const std::string& k) const { return as_general(*this).applies(a, k); }
inline bool Ontology::required(const Axis& a, const std::string& k) const { return as_general(*this).required(a, k); }

// What kybernesis asks of an ontology of facts beyond kategoria's constraints: one root, the kind every fact is.
inline general::Requirements requirements() {
  general::Requirements r;
  r.one_root = true;
  return r;
}

namespace detail {

// A verdict of kategoria as kybernesis's (apodeixis's): the two carry the same status, claim, reason, evidence and count.
inline Verdict verdict_of(const ::kategoria::kernel::Verdict& v) {
  Verdict out;
  out.status = v.holds() ? kernel::Status::holds : v.fails() ? kernel::Status::fails : kernel::Status::undecided;
  out.claim = v.claim, out.reason = v.reason, out.examined = v.examined;
  for (const auto& e : v.evidence) out.with(e.role, e.value);
  return out;
}

// kategoria's check under kybernesis's name for it: the register of a kind lying at or below its parent's is, in the order of
// aboutness, a kind never more about what obtains than its parent.
inline Check check_of(const general::Check& c) {
  const std::string name = c.name == general::register_constraint ? "a kind is never more about what obtains than the kind it is a kind of" : c.name;
  return {name, verdict_of(c.verdict), c.kind};
}

}  // namespace detail

// ---- The language ---------------------------------------------------------------------------------------------------------------

struct Reading {
  Ontology ontology;
  std::vector<Fault> faults;  // syntax only
  bool ok() const { return faults.empty(); }
};

// Reads an ontology. Every statement is parsed; a wrong one is reported with its line and what could have come next.
inline Reading read(std::string_view script) {
  auto g = general::read(script);
  return {from_general(g.ontology), std::move(g.faults)};
}

// Prints an ontology as a script that reads back to it.
inline std::string print(const Ontology& o) { return general::print(as_general(o)); }

// ---- Admission of an ontology -----------------------------------------------------------------------------------------------------

// The script of an ontology's categorical claims, in kategoria's language.
inline std::string categorical_script(const Ontology& o) { return general::categorical_script(as_general(o), requirements()); }

struct Verification {
  std::vector<Check> checks;
  Verdict verdict;
  bool admitted() const { return verdict.holds(); }
};

inline std::vector<Check> constraints(const Ontology& o) {
  std::vector<Check> out;
  for (const auto& c : general::constraints(as_general(o))) out.push_back(detail::check_of(c));
  return out;
}

// Every check of an ontology, and whether it is admitted: kategoria's constraints, and its categorical claims taken together as
// one check. The categorical claims are asked only of a declaration whose constraints hold, so that kategoria is never asked about
// a forest that is not one.
inline Verification verify(const Ontology& o) {
  const auto g = general::verify(as_general(o), requirements());
  Verification v;
  bool sound = true;
  Verdict categorical = Verdict::yes("the categorical claims of the ontology");
  for (const auto& c : g.checks) {
    if (c.kind != "category") {
      v.checks.push_back(detail::check_of(c));
      sound = sound && c.verdict.holds();
    } else if (categorical.holds() && !c.verdict.holds()) {
      const std::string why = c.verdict.claim + ": " + c.verdict.reason;
      categorical = c.verdict.fails() ? Verdict::no("the categorical claims of the ontology", why) : Verdict::unknown("the categorical claims of the ontology", why);
    }
  }
  if (sound) {
    v.checks.push_back({"the registers and the kinds are orders, the kinds have one root, and the register of a kind is a functor of their orders", categorical, "category"});
  } else {
    v.checks.push_back({"the categorical claims", Verdict::unknown("the categorical claims", "they need a declaration whose constraints hold"), "category"});
  }
  v.verdict = kernel::all_of(v.checks, "the ontology " + o.name + " (version " + std::to_string(o.version) + ") is admitted");
  return v;
}

// ---- Records of facts ---------------------------------------------------------------------------------------------------------------

// Every way a record fails its ontology, each named: an unknown kind, an axis that does not apply or has no such value, a required
// axis missing, a link whose relation or ends do not fit.
inline std::vector<Problem> problems(const Ontology& o, const Record& r) { return general::problems(as_general(o), r); }

// ---- Revisions -----------------------------------------------------------------------------------------------------------------------

struct Admission {
  std::vector<Check> checks;
  std::vector<std::string> changes;  // what the revision changes, by name
  Verdict verdict;
  bool admitted() const { return verdict.holds(); }
};

// Whether a revision of an ontology is admitted with its mapping, and what it changes.
inline Admission admit(const Ontology& from, const Ontology& to, const Mapping& m) {
  general::Conditions cond;
  cond.requirements = requirements();
  const auto g = general::admit(as_general(from), as_general(to), m, cond);
  Admission a;
  for (const auto& c : g.checks) a.checks.push_back(detail::check_of(c));
  a.changes = g.changes;
  a.verdict = kernel::all_of(a.checks, "the revision of " + from.name + " from version " + std::to_string(from.version) + " to " + std::to_string(to.version) + " is admitted");
  return a;
}

// A record carried along an admitted revision.
inline Migrated migrate(const Record& r, const Ontology& from, const Ontology& to, const Mapping& m) { return general::migrate(r, as_general(from), as_general(to), m); }

}  // namespace kybernesis::ontology
