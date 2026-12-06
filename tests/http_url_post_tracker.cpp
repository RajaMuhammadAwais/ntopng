#include "HTTPURLPostTracker.h"

#include <cassert>
#include <string>

int main() {
  HTTPURLPostTracker tracker;
  std::string endpoint;
  std::uint32_t requests = 0;

  tracker.addPostRequest("http://example.test/login?user=alice", 100);
  tracker.addPostRequest("http://example.test/login?user=bob", 101);
  tracker.addPostRequest("example.test/login#fragment", 102);
  tracker.addPostRequest("example.test/api/write?token=secret", 102);
  tracker.addPostRequest("example.test/ignored", -1);
  tracker.addPostRequest(NULL, 102);

  assert(tracker.getMostFrequentEndpoint(102, &endpoint, &requests));
  assert(endpoint == "example.test/login");
  assert(requests == 3);

  assert(tracker.getMostFrequentEndpoint(160, &endpoint, &requests));
  assert(endpoint == "example.test/login");
  assert(requests == 2);

  assert(tracker.getMostFrequentEndpoint(161, &endpoint, &requests));
  assert(requests == 1);
  assert(!tracker.getMostFrequentEndpoint(162, &endpoint, &requests));

  HTTPURLPostTracker path_delimiter;
  path_delimiter.addPostRequest("example.test/redirect/http://target", 100);
  assert(path_delimiter.getMostFrequentEndpoint(100, &endpoint, &requests));
  assert(endpoint == "example.test/redirect/http://target");
  assert(requests == 1);

  HTTPURLPostTracker reordered;
  reordered.addPostRequest("example.test/login", 100);
  reordered.addPostRequest("example.test/login", 160);
  reordered.addPostRequest("example.test/login", 100);
  reordered.addPostRequest("example.test/login", 159);
  assert(reordered.getMostFrequentEndpoint(160, &endpoint, &requests));
  assert(endpoint == "example.test/login");
  assert(requests == 2);

  for (std::uint32_t i = 0; i < 17; ++i) {
    std::string url = "host.test/path/" + std::to_string(i);
    tracker.addPostRequest(url.c_str(), 200);
  }
  tracker.addPostRequest("host.test/path/16?password=not-stored", 201);
  assert(tracker.getMostFrequentEndpoint(201, &endpoint, &requests));
  assert(endpoint == "host.test/path/16");
  assert(requests == 2);

  HTTPURLPostTracker bounded;
  std::string long_url = "host.test/" + std::string(300, 'x');
  bounded.addPostRequest(long_url.c_str(), 300);
  assert(bounded.getMostFrequentEndpoint(300, &endpoint, &requests));
  assert(endpoint.size() == 256);
  assert(requests == 1);

  return 0;
}
