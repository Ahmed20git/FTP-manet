/*
 * Copyright (c) 2008 INRIA
 *
 * SPDX-License-Identifier: GPL-2.0-only
 *
 * Author: Mathieu Lacage <mathieu.lacage@sophia.inria.fr>
 */
#include "olsr2_0-helper.h"

#include "ns3/ipv4-list-routing.h"
#include "ns3/names.h"
#include "ns3/node-list.h"
#include "ns3/olsr2.0-routing-protocol.h"
#include "ns3/ptr.h"

namespace ns3
{

Olsr2_0Helper::Olsr2_0Helper()
{
    m_agentFactory.SetTypeId("ns3::olsr2_0::RoutingProtocol");
}

Olsr2_0Helper::Olsr2_0Helper(const Olsr2_0Helper& o)
    : m_agentFactory(o.m_agentFactory)
{
    m_interfaceExclusions = o.m_interfaceExclusions;
}

Olsr2_0Helper*
Olsr2_0Helper::Copy() const
{
    return new Olsr2_0Helper(*this);
}

void
Olsr2_0Helper::ExcludeInterface(Ptr<Node> node, uint32_t interface)
{
    auto it = m_interfaceExclusions.find(node);

    if (it == m_interfaceExclusions.end())
    {
        std::set<uint32_t> interfaces;
        interfaces.insert(interface);

        m_interfaceExclusions.insert(std::make_pair(node, std::set<uint32_t>(interfaces)));
    }
    else
    {
        it->second.insert(interface);
    }
}

Ptr<Ipv4RoutingProtocol>
Olsr2_0Helper::Create(Ptr<Node> node) const
{
    Ptr<olsr2_0::RoutingProtocol> agent = m_agentFactory.Create<olsr2_0::RoutingProtocol>();

    auto it = m_interfaceExclusions.find(node);

    if (it != m_interfaceExclusions.end())
    {
        agent->SetInterfaceExclusions(it->second);
    }

    node->AggregateObject(agent);
    return agent;
}

void
Olsr2_0Helper::Set(std::string name, const AttributeValue& value)
{
    m_agentFactory.Set(name, value);
}

int64_t
Olsr2_0Helper::AssignStreams(NodeContainer c, int64_t stream)
{
    int64_t currentStream = stream;
    Ptr<Node> node;
    for (auto i = c.Begin(); i != c.End(); ++i)
    {
        node = (*i);
        Ptr<Ipv4> ipv4 = node->GetObject<Ipv4>();
        NS_ASSERT_MSG(ipv4, "Ipv4 not installed on node");
        Ptr<Ipv4RoutingProtocol> proto = ipv4->GetRoutingProtocol();
        NS_ASSERT_MSG(proto, "Ipv4 routing not installed on node");
        Ptr<olsr2_0::RoutingProtocol> olsr = DynamicCast<olsr2_0::RoutingProtocol>(proto);
        if (olsr)
        {
            currentStream += olsr->AssignStreams(currentStream);
            continue;
        }
        // Olsr may also be in a list
        Ptr<Ipv4ListRouting> list = DynamicCast<Ipv4ListRouting>(proto);
        if (list)
        {
            int16_t priority;
            Ptr<Ipv4RoutingProtocol> listProto;
            Ptr<olsr2_0::RoutingProtocol> listOlsr;
            for (uint32_t i = 0; i < list->GetNRoutingProtocols(); i++)
            {
                listProto = list->GetRoutingProtocol(i, priority);
                listOlsr = DynamicCast<olsr2_0::RoutingProtocol>(listProto);
                if (listOlsr)
                {
                    currentStream += listOlsr->AssignStreams(currentStream);
                    break;
                }
            }
        }
    }
    return (currentStream - stream);
}

} // namespace ns3
