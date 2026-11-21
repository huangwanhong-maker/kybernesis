// Scorecards: declared schemes of statements scored on ordinal levels and aggregated by declared rules, each score with its
// justification (decision 0006).
//
// A scorecard (a resilience scorecard of a city, a public financial management assessment, a governance or capacity index) is
// a scheme: levels, lowest first, each with what it means; statements to be scored; and nodes that aggregate statements or other
// nodes by a declared rule. An assessment scores each statement at a level, or not applicable, or not rated, with the evidence
// it rests on and who scored it. What a node gives depends on its rule, and the rules are of two kinds:
//
//   rules meaningful on an ordinal scale, whose result does not change under any strictly increasing re-coding of the levels
//   (decision 0002; Roberts 1979, Measurement Theory, ch. 2):
//     weakest_link   the lowest child's level, with a "+" when a declared option asks it and any other child is higher (the
//                    form of PEFA's method M1);
//     conversion     a table the scheme declares, from the multiset of the children's levels to a level (the form of PEFA's
//                    method M2, whose table is the scheme's data, never this code's);
//     median         the lower median of the children's levels (an element of the scale, never a midpoint between two);
//     threshold      the first of declared conditions "level L when at least k children are at M or above" that holds, the
//                    lowest level otherwise: non-compensatory, a strength elsewhere never buys back a weakness;
//     profile        the count of children at each level, and no single level;
//   and the one rule that is not:
//     interval_mean  the mean of numbers the scheme declares for its levels, computed only when it declares them, and marked as
//                    assuming that the levels are equally spaced: a comparison of such means is not meaningful on the ordinal
//                    scale the levels are, and the comparison says so (kernel::meaningful).
//
// Not applicable is left out of every rule. Not rated is left out where the node declares so, and otherwise leaves the node not
// rated, said so. Comparisons of two assessments go statement by statement and node by node, by order only. The agreement of
// several assessors scoring the same statements is Krippendorff's α with the ordinal metric (nomos's agreement of coders). The
// statements scored at or below a declared level are the scorecard's weaknesses, each with its evidence: what a programme of
// learning or investment may take as needs.
#pragma once

#include <kybernesis/kernel/scales.hpp>

#include <nomos/measurement/agreement.hpp>

#include <algorithm>
#include <cmath>
#include <functional>
#include <limits>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <vector>

namespace kybernesis::scorecards {

using kernel::Verdict;

enum class Rule { weakest_link, conversion, median, threshold, profile, interval_mean };

inline const char* name(Rule r) {
  switch (r) {
    case Rule::weakest_link: return "weakest link";
    case Rule::conversion: return "conversion table";
    case Rule::median: return "lower median";
    case Rule::threshold: return "threshold";
    case Rule::profile: return "profile";
    case Rule::interval_mean: return "interval mean";
  }
  return "?";
}

inline Rule rule_of(const std::string& s) {
  if (s == "weakest_link") return Rule::weakest_link;
  if (s == "conversion") return Rule::conversion;
  if (s == "median") return Rule::median;
  if (s == "threshold") return Rule::threshold;
  if (s == "profile") return Rule::profile;
  if (s == "interval_mean") return Rule::interval_mean;
  throw std::invalid_argument("kybernesis::scorecards: a rule is weakest_link, conversion, median, threshold, profile or interval_mean, not '" + s + "'");
}

inline bool meaningful_on_ordinal(Rule r) { return r != Rule::interval_mean; }

struct Level {
  std::string code, meaning;
};

struct Statement {
  std::string id, text, guidance;
};

struct Threshold {
  std::string level;          // the node's level when the condition holds
  std::size_t at_least = 0;   // how many children
  std::string of_level;       // at this level or above
};

struct Node {
  std::string id, title;
  std::vector<std::string> children;      // statements' or nodes' ids
  Rule rule = Rule::weakest_link;
  bool plus = false;                      // weakest link: a "+" when any other child is higher
  std::map<std::string, std::string> table;  // conversion: the children's levels, highest first, joined by spaces -> a level
  std::vector<Threshold> thresholds;      // threshold: read in order
  bool exclude_unrated = false;           // not rated left out (true) or leaving the node not rated (false)
};

struct Scheme {
  std::string name, source;
  std::vector<Level> levels;              // lowest first
  std::vector<double> values;             // a number for each level, only for interval_mean; empty otherwise
  std::vector<Statement> statements;
  std::vector<Node> nodes;
  std::string root;
};

inline const std::string not_applicable = "NA", not_rated = "NR";

struct Evidence {
  std::string text, source;
};

struct Score {
  std::string statement, level;           // a level's code, NA or NR
  std::vector<Evidence> evidence;
  std::string assessor, note;
};

struct Card {
  std::string unit, date, assessor;       // what is assessed, when, by whom (a score may name another assessor)
  std::vector<Score> scores;
};

struct NodeResult {
  std::string node;
  bool rated = true;
  long level = -1;                        // an index into the levels; −1 for a profile, an interval mean, or not rated
  bool plus = false;
  std::vector<std::size_t> profile;       // counts at each level of the children used
  double value = std::numeric_limits<double>::quiet_NaN();  // interval mean
  bool assumes_interval = false;
  std::vector<std::string> decided_by;    // the children that fixed the result
  std::size_t used = 0, left_out = 0;
  std::string why;
  std::string code(const Scheme& s) const {
    if (!rated) return not_rated;
    if (level < 0) return "";
    return s.levels[static_cast<std::size_t>(level)].code + (plus ? "+" : "");
  }
};

struct Scored {
  std::map<std::string, NodeResult> nodes;
  std::vector<std::string> unjustified;   // statements scored at a level with no evidence
  std::vector<std::string> unscored;      // statements of the scheme the card does not score
};

namespace detail {

inline long level_index(const Scheme& s, const std::string& code) {
  for (std::size_t k = 0; k < s.levels.size(); k++)
    if (s.levels[k].code == code) return static_cast<long>(k);
  return -1;
}

inline const Statement* statement(const Scheme& s, const std::string& id) {
  for (const auto& x : s.statements)
    if (x.id == id) return &x;
  return nullptr;
}

inline const Node* node(const Scheme& s, const std::string& id) {
  for (const auto& x : s.nodes)
    if (x.id == id) return &x;
  return nullptr;
}

}  // namespace detail

// Refuses a scheme whose nodes name what it lacks, whose aggregation is not a tree reaching every node from the root without a
// cycle, or whose rules lack what they need.
inline void validate(const Scheme& s) {
  if (s.levels.size() < 2) throw std::invalid_argument("kybernesis::scorecards: a scheme has at least two levels");
  std::set<std::string> ids;
  for (const auto& l : s.levels)
    if (l.code.empty() || l.code == not_applicable || l.code == not_rated || !ids.insert("level:" + l.code).second)
      throw std::invalid_argument("kybernesis::scorecards: levels have codes of their own, other than NA and NR");
  for (const auto& x : s.statements)
    if (!ids.insert(x.id).second) throw std::invalid_argument("kybernesis::scorecards: two statements or nodes with the id " + x.id);
  for (const auto& n : s.nodes) {
    if (!ids.insert(n.id).second) throw std::invalid_argument("kybernesis::scorecards: two statements or nodes with the id " + n.id);
    if (n.children.empty()) throw std::invalid_argument("kybernesis::scorecards: the node " + n.id + " aggregates nothing");
    if (n.rule == Rule::threshold && n.thresholds.empty()) throw std::invalid_argument("kybernesis::scorecards: the node " + n.id + " has a threshold rule and no conditions");
    for (const auto& t : n.thresholds)
      if (detail::level_index(s, t.level) < 0 || detail::level_index(s, t.of_level) < 0)
        throw std::invalid_argument("kybernesis::scorecards: a condition of " + n.id + " names a level the scheme lacks");
    for (const auto& [k, v] : n.table) {
      (void)k;
      if (detail::level_index(s, v.back() == '+' ? v.substr(0, v.size() - 1) : v) < 0) throw std::invalid_argument("kybernesis::scorecards: the table of " + n.id + " gives a level the scheme lacks: " + v);
    }
    if (n.rule == Rule::interval_mean && s.values.size() != s.levels.size())
      throw std::invalid_argument("kybernesis::scorecards: the node " + n.id + " takes an interval mean, and the scheme declares no number for each level");
  }
  if (!detail::node(s, s.root)) throw std::invalid_argument("kybernesis::scorecards: the root " + s.root + " is not a node of the scheme");
  // Every child exists; the nodes form a tree under the root (each reached once), with no cycle.
  std::map<std::string, int> parents;
  for (const auto& n : s.nodes)
    for (const auto& c : n.children) {
      if (!detail::statement(s, c) && !detail::node(s, c)) throw std::invalid_argument("kybernesis::scorecards: the node " + n.id + " aggregates " + c + ", which the scheme lacks");
      if (++parents[c] > 1) throw std::invalid_argument("kybernesis::scorecards: " + c + " is aggregated by two nodes");
    }
  // With at most one parent for each part, a cycle exists exactly when the root has a parent: a cycle reached from the root would
  // need a part with two parents, its parent in the cycle and the one through which it is reached.
  if (parents.count(s.root)) throw std::invalid_argument("kybernesis::scorecards: the root " + s.root + " is aggregated by a node: the aggregation has a cycle");
  std::set<std::string> seen;
  std::function<void(const std::string&)> walk = [&](const std::string& id) {
    if (!seen.insert(id).second) return;
    if (const auto* n = detail::node(s, id))
      for (const auto& c : n->children) walk(c);
  };
  walk(s.root);
  for (const auto& n : s.nodes)
    if (!seen.count(n.id)) throw std::invalid_argument("kybernesis::scorecards: the node " + n.id + " is not reached from the root");
}

namespace detail {

struct Child {
  std::string id;
  long level = -1;   // −1: no single level
  bool rated = true, applicable = true;
};

inline std::string join_desc(std::vector<long> ls, const Scheme& s) {
  std::sort(ls.begin(), ls.end(), std::greater<long>());
  std::string k;
  for (long l : ls) k += (k.empty() ? "" : " ") + s.levels[static_cast<std::size_t>(l)].code;
  return k;
}

}  // namespace detail

inline Scored score(const Scheme& s, const Card& c) {
  validate(s);
  Scored out;
  std::map<std::string, const Score*> by;
  for (const auto& x : c.scores) {
    if (!detail::statement(s, x.statement)) throw std::invalid_argument("kybernesis::scorecards: the card scores " + x.statement + ", which the scheme lacks");
    if (x.level != not_applicable && x.level != not_rated && detail::level_index(s, x.level) < 0)
      throw std::invalid_argument("kybernesis::scorecards: " + x.statement + " is scored '" + x.level + "', not a level of the scheme, NA or NR");
    if (!by.emplace(x.statement, &x).second) throw std::invalid_argument("kybernesis::scorecards: the card scores " + x.statement + " twice");
    if (x.level != not_applicable && x.level != not_rated && x.evidence.empty()) out.unjustified.push_back(x.statement);
  }
  for (const auto& st : s.statements)
    if (!by.count(st.id)) out.unscored.push_back(st.id);
  std::function<detail::Child(const std::string&)> eval = [&](const std::string& id) -> detail::Child {
    if (detail::statement(s, id)) {
      const auto it = by.find(id);
      if (it == by.end() || it->second->level == not_rated) return {id, -1, false, true};
      if (it->second->level == not_applicable) return {id, -1, true, false};
      return {id, detail::level_index(s, it->second->level), true, true};
    }
    const Node& n = *detail::node(s, id);
    NodeResult r;
    r.node = n.id;
    r.profile.assign(s.levels.size(), 0);
    std::vector<detail::Child> kids;
    bool unrated = false;
    for (const auto& ch : n.children) {
      auto k = eval(ch);
      if (!k.applicable) { r.left_out++; continue; }
      if (!k.rated) {
        r.left_out++;
        if (!n.exclude_unrated) unrated = true;
        continue;
      }
      if (k.level < 0) throw std::invalid_argument("kybernesis::scorecards: " + ch + " gives no single level (a profile or an interval mean) and cannot be aggregated by " + n.id);
      kids.push_back(k);
      r.profile[static_cast<std::size_t>(k.level)]++;
    }
    r.used = kids.size();
    if (unrated || kids.empty()) {
      r.rated = false;
      r.why = unrated ? "not rated: a part is not rated and the node does not leave it out" : "not rated: nothing applicable was scored";
      out.nodes[n.id] = r;
      return {n.id, -1, false, true};
    }
    std::vector<long> ls;
    for (const auto& k : kids) ls.push_back(k.level);
    const std::string& top = s.levels.back().code;
    (void)top;
    switch (n.rule) {
      case Rule::weakest_link: {
        const long lo = *std::min_element(ls.begin(), ls.end());
        r.level = lo;
        r.plus = n.plus && std::any_of(ls.begin(), ls.end(), [&](long l) { return l > lo; });
        for (const auto& k : kids)
          if (k.level == lo) r.decided_by.push_back(k.id);
        r.why = "the weakest part at " + s.levels[static_cast<std::size_t>(lo)].code + (r.plus ? ", another higher" : "");
        break;
      }
      case Rule::conversion: {
        const std::string key = detail::join_desc(ls, s);
        const auto it = n.table.find(key);
        if (it == n.table.end()) throw std::invalid_argument("kybernesis::scorecards: the table of " + n.id + " gives no level for " + key);
        std::string v = it->second;
        if (!v.empty() && v.back() == '+') r.plus = true, v.pop_back();
        r.level = detail::level_index(s, v);
        for (const auto& k : kids) r.decided_by.push_back(k.id);
        r.why = "the table: " + key + " gives " + it->second;
        break;
      }
      case Rule::median: {
        std::vector<long> sorted = ls;
        std::sort(sorted.begin(), sorted.end());
        r.level = sorted[(sorted.size() - 1) / 2];
        r.why = "the lower median of " + std::to_string(sorted.size()) + " parts";
        for (const auto& k : kids)
          if (k.level == r.level) r.decided_by.push_back(k.id);
        break;
      }
      case Rule::threshold: {
        r.level = 0;
        r.why = "no condition holds: the lowest level";
        for (const auto& t : n.thresholds) {
          const long m = detail::level_index(s, t.of_level);
          std::size_t count = 0;
          for (long l : ls) count += l >= m;
          if (count >= t.at_least) {
            r.level = detail::level_index(s, t.level);
            r.why = std::to_string(count) + " parts at " + t.of_level + " or above (at least " + std::to_string(t.at_least) + " asked)";
            for (const auto& k : kids)
              if (k.level >= m) r.decided_by.push_back(k.id);
            break;
          }
        }
        break;
      }
      case Rule::profile:
        r.level = -1;
        r.why = "a profile: the parts counted at each level, no single level";
        break;
      case Rule::interval_mean: {
        double m = 0;
        for (long l : ls) m += s.values[static_cast<std::size_t>(l)] / static_cast<double>(ls.size());
        r.value = m, r.assumes_interval = true, r.level = -1;
        r.why = "the mean of the declared numbers of the levels, assuming them equally meaningful apart: not meaningful on the ordinal scale";
        break;
      }
    }
    out.nodes[n.id] = r;
    return {n.id, n.rule == Rule::profile || n.rule == Rule::interval_mean ? -1 : r.level, true, true};
  };
  eval(s.root);
  return out;
}

// ---- two assessments compared ----------------------------------------------------------------------------------------------------

struct Change {
  std::string id;      // a statement's or node's id
  std::string before, after;
  int direction = 0;   // +1 higher, −1 lower, 0 the same; by order alone
  bool comparable = true;
  Verdict meaningful;  // for nodes: whether "after is higher than before" is meaningful on the ordinal scale of the levels
};

inline std::vector<Change> compare(const Scheme& s, const Card& before, const Card& after) {
  const auto a = score(s, before), b = score(s, after);
  std::vector<Change> out;
  auto level_of = [&](const Card& c, const std::string& id) -> std::string {
    for (const auto& x : c.scores)
      if (x.statement == id) return x.level;
    return not_rated;
  };
  for (const auto& st : s.statements) {
    Change ch;
    ch.id = st.id, ch.before = level_of(before, st.id), ch.after = level_of(after, st.id);
    const long i = detail::level_index(s, ch.before), j = detail::level_index(s, ch.after);
    ch.comparable = i >= 0 && j >= 0;
    ch.direction = ch.comparable ? (j > i) - (j < i) : 0;
    out.push_back(ch);
  }
  for (const auto& n : s.nodes) {
    const auto& x = a.nodes.at(n.id);
    const auto& y = b.nodes.at(n.id);
    Change ch;
    ch.id = n.id;
    if (n.rule == Rule::interval_mean) {
      ch.before = x.rated ? std::to_string(x.value) : not_rated, ch.after = y.rated ? std::to_string(y.value) : not_rated;
      ch.comparable = x.rated && y.rated;
      ch.direction = ch.comparable ? (y.value > x.value) - (y.value < x.value) : 0;
      // The claim "the mean rose", tested against strictly increasing re-codings of the levels on the two cards' children.
      std::vector<double> codes;
      for (std::size_t k = 0; k < s.levels.size(); k++) codes.push_back(static_cast<double>(k));
      std::vector<long> ka, kb;
      for (const auto& c : n.children) {
        const long i = detail::level_index(s, level_of(before, c)), j = detail::level_index(s, level_of(after, c));
        if (i >= 0) ka.push_back(i);
        if (j >= 0) kb.push_back(j);
      }
      ch.meaningful = kernel::meaningful(kernel::Scale::ordinal, codes,
                                         [&](const std::vector<double>& v) {
                                           double ma = 0, mb = 0;
                                           for (long i : ka) ma += v[static_cast<std::size_t>(i)] / static_cast<double>(ka.size());
                                           for (long j : kb) mb += v[static_cast<std::size_t>(j)] / static_cast<double>(kb.size());
                                           return mb > ma;
                                         },
                                         "the interval mean of " + n.id + " rose");
    } else if (n.rule == Rule::profile) {
      ch.comparable = false;
      ch.before = ch.after = "a profile";
      ch.meaningful = Verdict::yes("a profile is compared level by level, not as one value", "counts at each level are invariant under re-coding");
    } else {
      ch.before = x.code(s), ch.after = y.code(s);
      ch.comparable = x.rated && y.rated;
      ch.direction = ch.comparable ? ((y.level > x.level) || (y.level == x.level && y.plus && !x.plus)) - ((y.level < x.level) || (y.level == x.level && x.plus && !y.plus)) : 0;
      ch.meaningful = Verdict::yes("a comparison of " + n.id + " by its " + name(n.rule) + " is meaningful on the ordinal scale",
                                   "the rule commutes with every strictly increasing re-coding of the levels");
    }
    out.push_back(ch);
  }
  return out;
}

// ---- several assessors ---------------------------------------------------------------------------------------------------------

// Krippendorff's α with the ordinal metric over the statements, each assessor's card a coder; NA and NR count as not coded.
inline double agreement(const Scheme& s, const std::vector<Card>& cards) {
  validate(s);
  if (cards.size() < 2) throw std::invalid_argument("kybernesis::scorecards: the agreement of at least two assessors");
  std::vector<std::vector<int>> data(cards.size(), std::vector<int>(s.statements.size(), -1));
  for (std::size_t c = 0; c < cards.size(); c++)
    for (const auto& x : cards[c].scores)
      for (std::size_t k = 0; k < s.statements.size(); k++)
        if (s.statements[k].id == x.statement) data[c][k] = static_cast<int>(detail::level_index(s, x.level));
  return nomos::measurement::krippendorff(data, s.levels.size(), nomos::measurement::Metric::ordinal);
}

// ---- weaknesses ----------------------------------------------------------------------------------------------------------------

struct Weakness {
  std::string statement, text, level;
  std::vector<Evidence> evidence;
};

// The statements scored at `at_or_below` or lower, lowest first: what a programme may take as needs, each with its evidence.
inline std::vector<Weakness> weaknesses(const Scheme& s, const Card& c, const std::string& at_or_below) {
  validate(s);
  const long cut = detail::level_index(s, at_or_below);
  if (cut < 0) throw std::invalid_argument("kybernesis::scorecards: weaknesses below a level the scheme lacks: " + at_or_below);
  std::vector<std::pair<long, Weakness>> w;
  for (const auto& x : c.scores) {
    const long l = detail::level_index(s, x.level);
    if (l >= 0 && l <= cut) w.push_back({l, {x.statement, detail::statement(s, x.statement)->text, x.level, x.evidence}});
  }
  std::stable_sort(w.begin(), w.end(), [](const auto& a, const auto& b) { return a.first < b.first; });
  std::vector<Weakness> out;
  for (auto& [l, x] : w) out.push_back(std::move(x));
  return out;
}

}  // namespace kybernesis::scorecards
