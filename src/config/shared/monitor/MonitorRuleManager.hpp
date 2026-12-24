#pragma once

#include <vector>
#include <optional>
#include <string>

#include "MonitorRule.hpp"
#include "../../../desktop/DesktopTypes.hpp"
#include "../../../helpers/memory/Memory.hpp"
#include "../../../helpers/signal/Signal.hpp"

namespace Config {
    class CMonitorRuleManager {
      public:
        CMonitorRuleManager();
        ~CMonitorRuleManager() = default;

        void                             clear();
        void                             add(CMonitorRule&&);

        void                             scheduleReload();

        void                             ensureMonitorStatus();
        void                             ensureVRR(PHLMONITOR pMonitor = nullptr);

        CMonitorRule                     get(const PHLMONITOR);

        // an output lent at runtime (a leasable rule through hyprctl eval), or taken back: it stays so when
        // the configuration, which knows nothing of it, is read again
        void                             setLent(const std::string& output, bool lent);
        bool                             isLent(const std::string& output) const;

        const std::vector<CMonitorRule>& all();
        std::vector<CMonitorRule>&       allMut();

        struct {
            CSignalT<> stateReloaded;
        } m_events;

      private:
        std::vector<CMonitorRule> m_rules;
        std::vector<std::string>  m_lent;
        bool                      m_reloadScheduled = false;

        struct {
            CHyprSignalListener preChecksRender;
        } m_listeners;
    };

    UP<CMonitorRuleManager>& monitorRuleMgr();
};