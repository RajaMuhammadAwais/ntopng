--
-- (C) 2026 - ntop.org
--

local host_alert_keys = require "host_alert_keys"
local classes = require "classes"
local alert = require "alert"

local host_alert_http_post_brute_force = classes.class(alert)

host_alert_http_post_brute_force.meta = {
  alert_key = host_alert_keys.host_alert_http_post_brute_force,
  i18n_title = "entity_thresholds.http_post_brute_force_title",
  icon = "fas fa-fw fa-key",
  has_attacker = true,
}

function host_alert_http_post_brute_force:init()
  self.super:init()
end

function host_alert_http_post_brute_force.format(ifid, alert, alert_type_params)
  local alert_consts = require("alert_consts")
  local entity = alert_consts.formatHostAlert(ifid, alert["ip"], alert["vlan_id"])

  return i18n("alert_messages.http_post_brute_force", {
    entity = entity,
    requests = alert_type_params.requests or 0,
    threshold = alert_type_params.threshold or 0,
  })
end

return host_alert_http_post_brute_force
