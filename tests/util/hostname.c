#include "clar_libgit2.h"
#include "net.h"

void test_hostname__matches_cert(void)
{
	cl_assert_equal_b(true, git_net_hostname_matches_cert("www.example.org", "*.example.org"));
	cl_assert_equal_b(true, git_net_hostname_matches_cert("www.foo.example.org", "*.foo.example.org"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("foo.example.org", "*.foo.example.org"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("www.example.org", "*.foo.example.org"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("example.org", "*.example.org"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("www.foo.example.org", "*.example.org"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("blah.www.www.example.org", "*.example.org"));

	/* Case-insensitive matching after wildcard */
	cl_assert_equal_b(true, git_net_hostname_matches_cert("foobar.example.org", "*BAR.example.org"));
	cl_assert_equal_b(true, git_net_hostname_matches_cert("FOOBAR.example.org", "*bar.example.org"));

	/* Backtracking when the character after wildcard repeats in the label */
	cl_assert_equal_b(true, git_net_hostname_matches_cert("aaab.example.org", "*ab.example.org"));
	cl_assert_equal_b(true, git_net_hostname_matches_cert("a-b-bar.example.org", "*-bar.example.org"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("a-b.bar.example.org", "*-bar.example.org"));

	/* Trailing wildcard must not cross subdomain boundaries */
	cl_assert_equal_b(true, git_net_hostname_matches_cert("foo.bar", "foo.*"));
	cl_assert_equal_b(false, git_net_hostname_matches_cert("foo.bar.org", "foo.*"));
}
