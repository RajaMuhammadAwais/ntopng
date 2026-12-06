/*
 * Bounded per-host HTTP POST endpoint counters for brute-force heuristics.
 * Query strings and fragments are deliberately excluded from stored keys.
 */
#ifndef _HTTP_URL_POST_TRACKER_H_
#define _HTTP_URL_POST_TRACKER_H_

#include <cctype>
#include <cstdint>
#include <cstring>
#include <ctime>
#include <limits>
#include <map>
#include <string>
#include <utility>

class HTTPURLPostTracker {
 private:
  static const time_t WINDOW_SECONDS = 60;
  static const std::size_t MAX_TRACKED_URLS = 16;
  static const std::size_t MAX_URL_LENGTH = 256;
  static const std::size_t MAX_INPUT_LENGTH = 512;

  struct EndpointStats {
    std::uint32_t requests[WINDOW_SECONDS];
    time_t last_seen;
    bool initialized;

    EndpointStats() : last_seen(0), initialized(false) {
      memset(requests, 0, sizeof(requests));
    }
  };

  std::map<std::string, EndpointStats> endpoints;

  static std::string normalizeEndpoint(const char *url) {
    if (url == NULL || url[0] == '\0') return std::string();

    std::size_t input_length = 0;
    while (input_length < MAX_INPUT_LENGTH && url[input_length] != '\0')
      ++input_length;

    std::string endpoint(url, input_length);
    std::size_t scheme = endpoint.find("://");
    if (scheme != std::string::npos) {
      std::size_t first_slash = endpoint.find('/');
      if (first_slash == std::string::npos || scheme < first_slash)
        endpoint.erase(0, scheme + 3);
    }

    std::size_t query_or_fragment = endpoint.find_first_of("?#");
    if (query_or_fragment != std::string::npos)
      endpoint.erase(query_or_fragment);

    std::string normalized;
    normalized.reserve(endpoint.size() < MAX_URL_LENGTH ? endpoint.size()
                                                        : MAX_URL_LENGTH);
    for (std::string::const_iterator it = endpoint.begin();
         it != endpoint.end() && normalized.size() < MAX_URL_LENGTH; ++it) {
      unsigned char c = static_cast<unsigned char>(*it);
      if (!std::iscntrl(c)) normalized.push_back(static_cast<char>(c));
    }

    return normalized;
  }

  void purgeIdleEndpoints(time_t now) {
    for (std::map<std::string, EndpointStats>::iterator it = endpoints.begin();
         it != endpoints.end();) {
      if (it->second.initialized && now >= it->second.last_seen &&
          now - it->second.last_seen >= WINDOW_SECONDS)
        it = endpoints.erase(it);
      else
        ++it;
    }
  }

 public:
  void addPostRequest(const char *url, time_t when) {
    if (when < 0) return;

    std::string endpoint = normalizeEndpoint(url);
    if (endpoint.empty()) return;

    purgeIdleEndpoints(when);

    std::map<std::string, EndpointStats>::iterator it = endpoints.find(endpoint);
    if (it == endpoints.end()) {
      if (endpoints.size() >= MAX_TRACKED_URLS) {
        std::map<std::string, EndpointStats>::iterator oldest = endpoints.begin();
        for (std::map<std::string, EndpointStats>::iterator candidate =
                 endpoints.begin();
             candidate != endpoints.end(); ++candidate) {
          if (candidate->second.last_seen < oldest->second.last_seen)
            oldest = candidate;
        }
        endpoints.erase(oldest);
      }
      it = endpoints.insert(std::make_pair(endpoint, EndpointStats())).first;
    }

    EndpointStats &stats = it->second;
    if (!stats.initialized) {
      stats.last_seen = when;
      stats.initialized = true;
    } else if (when > stats.last_seen) {
      time_t elapsed = when - stats.last_seen;
      if (elapsed >= WINDOW_SECONDS) {
        memset(stats.requests, 0, sizeof(stats.requests));
      } else {
        std::size_t index = static_cast<std::size_t>(
            (stats.last_seen % WINDOW_SECONDS + 1) % WINDOW_SECONDS);
        for (time_t i = 0; i < elapsed; ++i) {
          stats.requests[index] = 0;
          index = (index + 1) % WINDOW_SECONDS;
        }
      }
      stats.last_seen = when;
    } else if (stats.last_seen - when >= WINDOW_SECONDS) {
      return;
    }

    std::size_t bucket_index = static_cast<std::size_t>(when % WINDOW_SECONDS);
    if (stats.requests[bucket_index] <
        std::numeric_limits<std::uint32_t>::max())
      ++stats.requests[bucket_index];
  }

  bool getMostFrequentEndpoint(time_t now, std::string *url,
                               std::uint32_t *requests) const {
    if (url != NULL) url->clear();
    if (requests != NULL) *requests = 0;
    if (now < 0 || url == NULL || requests == NULL) return false;

    std::uint32_t max_requests = 0;
    std::string max_url;
    for (std::map<std::string, EndpointStats>::const_iterator it =
             endpoints.begin();
         it != endpoints.end(); ++it) {
      const EndpointStats &stats = it->second;
      if (!stats.initialized) continue;

      std::uint32_t endpoint_requests = 0;
      for (std::size_t i = 0; i < WINDOW_SECONDS; ++i) {
        if (!stats.requests[i]) continue;

        time_t slot = static_cast<time_t>(i);
        time_t age = (stats.last_seen % WINDOW_SECONDS + WINDOW_SECONDS - slot) %
                     WINDOW_SECONDS;
        time_t bucket_time = stats.last_seen - age;
        if (now >= bucket_time && now - bucket_time < WINDOW_SECONDS) {
          if (std::numeric_limits<std::uint32_t>::max() - endpoint_requests <
              stats.requests[i])
            endpoint_requests = std::numeric_limits<std::uint32_t>::max();
          else
            endpoint_requests += stats.requests[i];
        }
      }

      if (endpoint_requests > max_requests) {
        max_requests = endpoint_requests;
        max_url = it->first;
      }
    }

    if (max_requests == 0) return false;
    *url = max_url;
    *requests = max_requests;
    return true;
  }
};

#endif /* _HTTP_URL_POST_TRACKER_H_ */
