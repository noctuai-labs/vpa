#include <gtest/gtest.h>

#include <nct_core/performance/report.hpp>

namespace nct::perf {

class PerformanceReportCreationTest : public ::testing::Test {

};

TEST_F(PerformanceReportCreationTest, CheckSingleReportCreation) {
//  given:
  auto timings = Timings();
  auto probe = ReportProbe(timings, datetime::from_unix_timestamp_ms(0));

// when:
  probe.report("first_checkpoint", datetime::from_unix_timestamp_ms(125));

// then:
  EXPECT_EQ(timings, Timings({
                                 {"first_checkpoint", datetime::Milliseconds(125)}
                             }));
}

TEST_F(PerformanceReportCreationTest, MultipleProbes) {
  //  given:
  auto timings = Timings();
  auto probe_1 = ReportProbe(timings, datetime::from_unix_timestamp_ms(0));
  auto probe_2 = ReportProbe(timings, datetime::from_unix_timestamp_ms(300));

// when:
  probe_1.report("probe1", datetime::from_unix_timestamp_ms(125));
  probe_2.report("probe2", datetime::from_unix_timestamp_ms(350));
// then:
  EXPECT_EQ(timings, Timings({
                                 {"probe1", datetime::Microseconds(125 * 1000)},
                                 {"probe2", datetime::Microseconds(50 * 1000)}
                             }));
}

TEST_F(PerformanceReportCreationTest, ReuseProbe) {
  //  given:
  auto timings = Timings();
  auto probe = ReportProbe(timings, datetime::from_unix_timestamp_ms(0));

// when:
  probe.report("probe1", datetime::from_unix_timestamp_ms(250));
  probe.report("probe2", datetime::from_unix_timestamp_ms(350));
// then:
  EXPECT_EQ(timings, Timings({
                                 {"probe1", datetime::Microseconds(250 * 1000)},
                                 {"probe2", datetime::Microseconds(100 * 1000)}
                             }));
}

TEST_F(PerformanceReportCreationTest, ResetProbe) {
  //  given:
  auto timings = Timings();
  auto probe = ReportProbe(timings, datetime::from_unix_timestamp_ms(0));

// when:
  probe.report("probe1", datetime::from_unix_timestamp_ms(125));
  probe.report("probe2", datetime::from_unix_timestamp_ms(175));
// then:
  EXPECT_EQ(timings, Timings({
                                 {"probe1", datetime::Milliseconds(125)},
                                 {"probe2", datetime::Milliseconds(50)}
                             }));
}

TEST_F(PerformanceReportCreationTest, TotalProbe) {
  //  given:
  auto timings = Timings();
  auto probe = ReportProbe(timings, datetime::from_unix_timestamp_ms(0));

// when:
  probe.report("probe1", datetime::from_unix_timestamp_ms(125));
  probe.report_total("probe2", datetime::from_unix_timestamp_ms(350));
// then:
  EXPECT_EQ(timings, Timings({
                                 {"probe1", datetime::Milliseconds(125)},
                                 {"probe2", datetime::Milliseconds(350)}
                             }));
}

TEST_F(PerformanceReportCreationTest, MergeReportInPlace) {
  auto timings_2 = Timings({
                               {"cp3", datetime::Milliseconds(420)}
                           });

  auto report_1 = Report(1, "report", Timings({
                                                  {"cp1", datetime::Milliseconds(150)},
                                                  {"cp2", datetime::Milliseconds(360)}
                                              }));

  report_1 += timings_2;

  EXPECT_EQ(report_1, Report(1, "report", Timings({
                                                      {"cp1", datetime::Milliseconds(150)},
                                                      {"cp2", datetime::Milliseconds(360)},
                                                      {"cp3", datetime::Milliseconds(420)}
                                                  })));
}
}