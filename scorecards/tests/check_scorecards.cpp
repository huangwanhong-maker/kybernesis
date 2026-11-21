// Checks of kybernesis/scorecards on invented schemes, every answer worked by hand: the weakest link with its "+"; a declared
// conversion table, and the refusal of a combination it does not give; the lower median, an element of the scale; threshold rules
// that a strength elsewhere does not buy back; a profile; an interval mean marked as assuming equal spacing, its comparison found
// not meaningful on the ordinal scale where the median's is; not applicable left out, not rated leaving a node unrated unless it
// declares otherwise; scores without evidence named; two assessments compared by order; the agreement of assessors by
// Krippendorff's ordinal α; the weaknesses below a level with their evidence; and schemes that name what they lack refused.

#include <kybernesis/scorecards/scorecards.hpp>

#include <calx/verification/check.hpp>

#include <cmath>
#include <functional>
#include <string>

using namespace kybernesis::scorecards;

namespace {

// Levels D < C < B < A; three indicators of three, two and four dimensions; the root a profile of the indicators.
Scheme invented() {
  Scheme s;
  s.name = "an invented assessment";
  s.source = "invented for the checks";
  s.levels = {{"D", "basic"}, {"C", "partial"}, {"B", "good"}, {"A", "sound"}};
  for (const char* id : {"i1.1", "i1.2", "i1.3", "i2.1", "i2.2", "i3.1", "i3.2", "i3.3", "i3.4"}) s.statements.push_back({id, std::string("statement ") + id, ""});
  Node i1{"i1", "first indicator", {"i1.1", "i1.2", "i1.3"}, Rule::weakest_link, true, {}, {}, false};
  Node i2{"i2", "second indicator", {"i2.1", "i2.2"}, Rule::conversion, false, {{"A A", "A"}, {"A B", "B+"}, {"B B", "B"}, {"B C", "C+"}, {"C C", "C"}}, {}, false};
  Node i3{"i3", "third indicator", {"i3.1", "i3.2", "i3.3", "i3.4"}, Rule::median, false, {}, {}, true};
  Node root{"all", "the assessment", {"i1", "i2", "i3"}, Rule::profile, false, {}, {}, true};
  s.nodes = {i1, i2, i3, root};
  s.root = "all";
  return s;
}

Card card(std::vector<std::pair<std::string, std::string>> levels, bool evidence = true) {
  Card c;
  c.unit = "an invented city", c.date = "2026-01-01", c.assessor = "the panel";
  for (auto& [id, l] : levels) c.scores.push_back({id, l, evidence ? std::vector<Evidence>{{"a document", "the archive"}} : std::vector<Evidence>{}, "", ""});
  return c;
}

bool refused(const std::function<void()>& f) {
  try {
    f();
  } catch (const std::invalid_argument&) {
    return true;
  }
  return false;
}

}  // namespace

int main() {
  calx::verification::Suite s;
  const auto S = invented();
  const auto c1 = card({{"i1.1", "B"}, {"i1.2", "C"}, {"i1.3", "A"}, {"i2.1", "B"}, {"i2.2", "A"}, {"i3.1", "D"}, {"i3.2", "C"}, {"i3.3", "A"}, {"i3.4", "A"}});
  const auto r = score(S, c1);
  s.require("the weakest link: B, C, A gives C, with a \"+\" since another is higher", r.nodes.at("i1").code(S) == "C+" && r.nodes.at("i1").decided_by == std::vector<std::string>{"i1.2"});
  s.require("a declared conversion table: A and B give B+", r.nodes.at("i2").code(S) == "B+");
  s.require("the lower median of D, C, A, A: C, an element of the scale (never a point between C and A)", r.nodes.at("i3").code(S) == "C");
  s.require("a profile of the three indicators: one at C (with its plus as C), one at B, one at C", r.nodes.at("all").profile == std::vector<std::size_t>({0, 2, 1, 0}) && r.nodes.at("all").level == -1);
  s.require("every score here has its evidence", r.unjustified.empty() && r.unscored.empty());
  {
    auto c = c1;
    c.scores[3].level = "C", c.scores[4].level = "A";  // A and C: a combination the table does not give
    s.require("a combination the table does not give is refused, named", refused([&] { score(S, c); }));
  }
  {
    // Not applicable is left out; not rated leaves a node unrated unless it declares otherwise.
    auto c = c1;
    c.scores[1].level = "NA";  // i1.2 not applicable: i1 is the weakest of B and A
    const auto x = score(S, c);
    s.require("not applicable is left out: B and A give B+", x.nodes.at("i1").code(S) == "B+" && x.nodes.at("i1").left_out == 1);
    c.scores[1].level = "NR";
    s.require("not rated leaves the weakest link unrated (it does not leave parts out)", !score(S, c).nodes.at("i1").rated && score(S, c).nodes.at("i1").code(S) == "NR");
    auto d = c1;
    d.scores[5].level = "NR";  // i3.1 not rated: the median node leaves it out, C, A, A gives A
    s.require("... where a node declares that it leaves the unrated out, the rest decide: C, A, A gives A", score(S, d).nodes.at("i3").code(S) == "A");
  }
  {
    auto c = card({{"i1.1", "B"}, {"i1.2", "C"}, {"i1.3", "A"}, {"i2.1", "B"}, {"i2.2", "A"}, {"i3.1", "D"}, {"i3.2", "C"}, {"i3.3", "A"}, {"i3.4", "A"}}, false);
    s.require("scores without evidence are named, all nine", score(S, c).unjustified.size() == 9);
  }
  {
    // Threshold, non-compensatory: B when at least three of four at B or above; C when at least two at C or above; D otherwise.
    Scheme t = S;
    t.nodes[2] = Node{"i3", "third indicator", {"i3.1", "i3.2", "i3.3", "i3.4"}, Rule::threshold, false, {}, {{"B", 3, "B"}, {"C", 2, "C"}}, false};
    const auto a = score(t, card({{"i1.1", "B"}, {"i1.2", "B"}, {"i1.3", "B"}, {"i2.1", "B"}, {"i2.2", "B"}, {"i3.1", "D"}, {"i3.2", "D"}, {"i3.3", "A"}, {"i3.4", "A"}}));
    s.require("a threshold rule: two at A and two at D give C, the strengths not buying back the weaknesses", a.nodes.at("i3").code(t) == "C");
    const auto b = score(t, card({{"i1.1", "B"}, {"i1.2", "B"}, {"i1.3", "B"}, {"i2.1", "B"}, {"i2.2", "B"}, {"i3.1", "D"}, {"i3.2", "B"}, {"i3.3", "B"}, {"i3.4", "A"}}));
    s.require("... and three at B or above give B", b.nodes.at("i3").code(t) == "B");
  }
  {
    // The interval mean, and why it is not meaningful: before D, D, A, A (codes 0, 0, 3, 3; mean 1.5); after B, B, B, B (mean 2,
    // higher). Re-coding the levels by x -> x^3 (strictly increasing) gives 13.5 before and 8 after: the claim reverses.
    Scheme mean_only;
    mean_only.name = "the mean alone", mean_only.levels = S.levels, mean_only.values = {0, 1, 2, 3};
    for (const char* id : {"q1", "q2", "q3", "q4"}) mean_only.statements.push_back({id, id, ""});
    mean_only.nodes = {Node{"mean", "a mean", {"q1", "q2", "q3", "q4"}, Rule::interval_mean, false, {}, {}, false}};
    mean_only.root = "mean";
    Scheme median_only = mean_only;
    median_only.nodes = {Node{"mean", "a median", {"q1", "q2", "q3", "q4"}, Rule::median, false, {}, {}, false}};
    const auto before = card({{"q1", "D"}, {"q2", "D"}, {"q3", "A"}, {"q4", "A"}}), after = card({{"q1", "B"}, {"q2", "B"}, {"q3", "B"}, {"q4", "B"}});
    const auto sm = score(mean_only, before);
    s.require("an interval mean is computed only with declared numbers, and marked as assuming equal spacing",
              sm.nodes.at("mean").assumes_interval && std::fabs(sm.nodes.at("mean").value - 1.5) < 1e-12);
    const auto ch = compare(mean_only, before, after);
    s.require("... its rise from 1.5 to 2 is not meaningful on the ordinal scale: a strictly increasing re-coding reverses it",
              ch.back().direction == 1 && !ch.back().meaningful.holds(), ch.back().meaningful.claim + ": " + ch.back().meaningful.reason + " (direction " + std::to_string(ch.back().direction) + ")");
    const auto cm = compare(median_only, before, after);
    s.require("the lower median's comparison is meaningful (D to B)", cm.back().direction == 1 && cm.back().meaningful.holds() && cm.back().before == "D" && cm.back().after == "B");
    s.require("a scheme asking an interval mean without numbers for its levels is refused", refused([&] {
      Scheme z = mean_only;
      z.values.clear();
      validate(z);
    }));
  }
  {
    const auto c2 = card({{"i1.1", "B"}, {"i1.2", "B"}, {"i1.3", "A"}, {"i2.1", "B"}, {"i2.2", "B"}, {"i3.1", "D"}, {"i3.2", "C"}, {"i3.3", "A"}, {"i3.4", "A"}});
    const auto ch = compare(S, c1, c2);
    int up = 0, down = 0;
    for (const auto& x : ch) up += x.direction > 0, down += x.direction < 0;
    // i1.2 C -> B up; i2.2 A -> B down; i1 C+ -> B+ up; i2 B+ -> B down.
    s.require("two assessments compared by order: two statements and two indicators moved, one up and one down each", up == 2 && down == 2);
  }
  {
    const auto a = card({{"i1.1", "B"}, {"i1.2", "C"}, {"i1.3", "A"}, {"i2.1", "B"}, {"i2.2", "A"}, {"i3.1", "D"}, {"i3.2", "C"}, {"i3.3", "A"}, {"i3.4", "A"}});
    s.check("two assessors who agree on every statement: Krippendorff's ordinal α = 1", agreement(S, {a, a}) - 1, 1e-12);
    std::vector<std::vector<int>> data = {{2, 1, 3, 2, 3, 0, 1, 3, 3}, {2, 2, 3, 2, 2, 0, 1, 3, 2}};
    const auto b = card({{"i1.1", "B"}, {"i1.2", "B"}, {"i1.3", "A"}, {"i2.1", "B"}, {"i2.2", "B"}, {"i3.1", "D"}, {"i3.2", "C"}, {"i3.3", "A"}, {"i3.4", "B"}});
    s.check("... and two who differ: α equal to nomos's ordinal α on the same codes",
            agreement(S, {a, b}) - nomos::measurement::krippendorff(data, 4, nomos::measurement::Metric::ordinal), 1e-12);
  }
  {
    const auto w = weaknesses(S, c1, "C");
    s.require("the weaknesses at C or below, lowest first, each with its evidence: i3.1 at D, then i1.2 and i3.2 at C",
              w.size() == 3 && w[0].statement == "i3.1" && w[0].level == "D" && w[1].level == "C" && w[2].level == "C" && !w[0].evidence.empty());
  }
  {
    Scheme bad = S;
    bad.nodes[0].children.push_back("i9");
    s.require("a node aggregating a statement the scheme lacks is refused", refused([&] { validate(bad); }));
    bad = S;
    bad.nodes[1].children.push_back("i1.1");
    s.require("a statement aggregated by two nodes is refused", refused([&] { validate(bad); }));
    bad = S;
    bad.nodes[2].children = {"all"};  // the third indicator aggregates the root, which aggregates it: a cycle, no part with two parents
    s.require("a cycle through the root is refused", refused([&] { validate(bad); }));
    auto c = c1;
    c.scores[0].level = "E";
    s.require("a score at a level the scheme lacks is refused", refused([&] { score(S, c); }));
  }
  return s.done();
}
