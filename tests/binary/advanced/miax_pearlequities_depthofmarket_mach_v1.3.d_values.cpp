// Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d canonical values, through the Advanced session layer: every value Advanced
// reads from each sample, at its address, held to what the model reads.

#include <cstdio>
#include <cstddef>
#include <cstdint>
#include <cstdlib>
#include <string>
#include <utility>
#include <vector>

#include "PcapIterator.hpp"
#include "Frame.hpp"
#include "tests/canonical/Canonical.hpp"
#include "cpp/binary/advanced/miax/pearlequities/depthofmarket/mach/v1.3.d/messages/session.hpp"

namespace protocol = ::miax::pearlequities::depthofmarket::mach::v1_3_d;

namespace {

// The handler the session layer hands each datagram's values to
struct Reader {
    canonical::Listing values;
    std::size_t index = 0;

    // the messages lay the transport header: each keeps its values at the message's own address
    protocol::seq_action on_transport_header(const protocol::mach_packet_header&, const packet::Frame&) {
        return protocol::seq_action::process;
    }

    // a message this test prints no values of still takes its entry
    template <typename Message>
    void on_message(const Message&, std::uint64_t, const protocol::mach_packet_header&) {
        ++index;
    }

    void on_message(const protocol::system_time_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.systemtimemessage";
        values[entry + ".payload.applicationmessage.data.systemtimemessage.seconds"] = canonical::number(message.fields.seconds.get().value());
    }

    void on_message(const protocol::symbol_update_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.symbolupdatemessage";
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.tickersymbol"] = canonical::text(std::string(message.fields.ticker_symbol.get().value()), ' ', false);
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.testsecurityindicator"] = canonical::text(canonical::character(message.fields.test_security_indicator.get().value()), ' ', false);
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.lotsize"] = canonical::number(message.fields.lot_size.get().value());
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.openingtime"] = canonical::text(std::string(message.fields.opening_time.get().value()), ' ', false);
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.closingtime"] = canonical::text(std::string(message.fields.closing_time.get().value()), ' ', false);
        values[entry + ".payload.applicationmessage.data.symbolupdatemessage.primarymarketcode"] = canonical::text(canonical::character(message.fields.primary_market_code.get().value()), ' ', false);
    }

    void on_message(const protocol::system_state_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.systemstatemessage";
        values[entry + ".payload.applicationmessage.data.systemstatemessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.systemstatemessage.domversion"] = canonical::text(std::string(message.fields.do_m_version.get().value()), ' ', false);
        values[entry + ".payload.applicationmessage.data.systemstatemessage.sessionid"] = canonical::number(message.fields.session_id.get().value());
        values[entry + ".payload.applicationmessage.data.systemstatemessage.systemstatus"] = canonical::text(canonical::character(message.fields.system_status.get().value()), ' ', false);
    }

    void on_message(const protocol::security_trading_status_notification_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.securitytradingstatusnotificationmessage";
        values[entry + ".payload.applicationmessage.data.securitytradingstatusnotificationmessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.securitytradingstatusnotificationmessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.securitytradingstatusnotificationmessage.tradingstatus"] = canonical::number(message.fields.trading_status.get().value());
        values[entry + ".payload.applicationmessage.data.securitytradingstatusnotificationmessage.marketstate"] = canonical::number(message.fields.market_state.get().value());
        values[entry + ".payload.applicationmessage.data.securitytradingstatusnotificationmessage.shortsalerestriction"] = canonical::text(canonical::character(message.fields.short_sale_restriction.get().value()), ' ', false);
    }

    void on_message(const protocol::symbol_clear_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.symbolclearmessage";
        values[entry + ".payload.applicationmessage.data.symbolclearmessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.symbolclearmessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
    }

    void on_message(const protocol::add_order_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.addordermessage";
        values[entry + ".payload.applicationmessage.data.addordermessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.addordermessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.addordermessage.orderid"] = canonical::number(message.fields.order_id.get().value());
        values[entry + ".payload.applicationmessage.data.addordermessage.orderside"] = canonical::text(canonical::character(message.fields.order_side.get().value()), ' ', false);
        values[entry + ".payload.applicationmessage.data.addordermessage.price"] = canonical::scaled(message.fields.price.get().value(), -6);
        values[entry + ".payload.applicationmessage.data.addordermessage.size"] = canonical::number(message.fields.size.get().value());
        values[entry + ".payload.applicationmessage.data.addordermessage.attributableid"] = canonical::opened(std::string(message.fields.attributable_id.get().value()), ' ', true, canonical::text(std::string(message.fields.attributable_id.get().value()), ' ', false));
    }

    void on_message(const protocol::modify_order_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.modifyordermessage";
        values[entry + ".payload.applicationmessage.data.modifyordermessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.modifyordermessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.modifyordermessage.orderid"] = canonical::number(message.fields.order_id.get().value());
        values[entry + ".payload.applicationmessage.data.modifyordermessage.price"] = canonical::scaled(message.fields.price.get().value(), -6);
        values[entry + ".payload.applicationmessage.data.modifyordermessage.size"] = canonical::number(message.fields.size.get().value());
        values[entry + ".payload.applicationmessage.data.modifyordermessage.modifyorderflags.orderposition"] = canonical::number(static_cast<std::uint64_t>(message.fields.modify_order_flags.has_order_position()));
    }

    void on_message(const protocol::delete_order_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.deleteordermessage";
        values[entry + ".payload.applicationmessage.data.deleteordermessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.deleteordermessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.deleteordermessage.orderid"] = canonical::number(message.fields.order_id.get().value());
    }

    void on_message(const protocol::order_execution_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.orderexecutionmessage";
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.orderid"] = canonical::number(message.fields.order_id.get().value());
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.price"] = canonical::scaled(message.fields.price.get().value(), -6);
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.size"] = canonical::number(message.fields.size.get().value());
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.orderexecutionflags.sipreporting"] = canonical::number(static_cast<std::uint64_t>(message.fields.order_execution_flags.has_sip_reporting()));
        values[entry + ".payload.applicationmessage.data.orderexecutionmessage.orderexecutionflags.tradedagainstretail"] = canonical::number(static_cast<std::uint64_t>(message.fields.order_execution_flags.has_traded_against_retail()));
    }

    void on_message(const protocol::trade_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.trademessage";
        values[entry + ".payload.applicationmessage.data.trademessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.trademessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.trademessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.applicationmessage.data.trademessage.correctionnumber"] = canonical::number(message.fields.correction_number.get().value());
        values[entry + ".payload.applicationmessage.data.trademessage.price"] = canonical::scaled(message.fields.price.get().value(), -6);
        values[entry + ".payload.applicationmessage.data.trademessage.size"] = canonical::number(message.fields.size.get().value());
        values[entry + ".payload.applicationmessage.data.trademessage.tradeflags.sipreporting"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_flags.has_sip_reporting()));
        values[entry + ".payload.applicationmessage.data.trademessage.tradeflags.retailtradeindicator"] = canonical::number(static_cast<std::uint64_t>(message.fields.trade_flags.has_retail_trade_indicator()));
    }

    void on_message(const protocol::trade_cancel_message& message, std::uint64_t, const protocol::mach_packet_header&) {
        const std::string entry = "udppacket.machmessage[" + std::to_string(index++) + "]";
        values[entry + ".machpacketheader.sequencenumber"] = canonical::number(message.header.sequence_number.get().value());
        values[entry + ".machpacketheader.machpacketlength"] = canonical::number(message.header.mach_packet_length.get().value());
        values[entry + ".machpacketheader.machpackettype"] = canonical::number(message.header.mach_packet_type.get().value());
        values[entry + ".machpacketheader.sessionnumber"] = canonical::number(message.header.session_number.get().value());
        values[entry + ".payload"] = "udppacket.machmessage.payload.applicationmessage";
        values[entry + ".payload.applicationmessage.messagetype"] = canonical::number(message.message_type.get().value());
        values[entry + ".payload.applicationmessage.data"] = "udppacket.machmessage.payload.applicationmessage.data.tradecancelmessage";
        values[entry + ".payload.applicationmessage.data.tradecancelmessage.nanoseconds"] = canonical::number(message.fields.nanoseconds.get().value());
        values[entry + ".payload.applicationmessage.data.tradecancelmessage.symbolid"] = canonical::number(message.fields.symbol_id.get().value());
        values[entry + ".payload.applicationmessage.data.tradecancelmessage.tradeid"] = canonical::number(message.fields.trade_id.get().value());
        values[entry + ".payload.applicationmessage.data.tradecancelmessage.correctionnumber"] = canonical::number(message.fields.correction_number.get().value());
        values[entry + ".payload.applicationmessage.data.tradecancelmessage.price"] = canonical::scaled(message.fields.price.get().value(), -6);
        values[entry + ".payload.applicationmessage.data.tradecancelmessage.size"] = canonical::number(message.fields.size.get().value());
    }
};

// The values Advanced reads from one datagram, by indexed address
canonical::Listing read(const packet::Frame& frame) {
    Reader reader;
    protocol::process_segment(reader, frame.payload, frame.payload_len, 0, frame);
    return reader.values;
}

// Read each datagram of a sample with Advanced and hold it to the model's values
int check(const char* name, const char* capture, const char* expected) {
    const char* packets = std::getenv("OMI_PACKETS_DIR");

    if (packets == nullptr) {
        std::printf("FAIL: OMI_PACKETS_DIR is not set\n");
        return 1;
    }

    const auto model = canonical::load(canonical::root() + "/" + expected);
    std::vector<std::pair<std::string, std::int64_t>> sources;
    sources.emplace_back(std::string{packets} + "/" + capture, 0);

    packet::PcapIterator captures(sources);
    std::size_t datagram = 0;
    int differences = 0;

    while (captures.advance()) {
        const packet::Frame frame(captures.data(), captures.length());

        if (!frame.valid() || !frame.is_udp()) { continue; }

        if (datagram >= model.size()) {
            std::printf("FAIL %s: more datagrams than the model read\n", name);
            return 1;
        }

        differences += canonical::compare(name, datagram, model[datagram], read(frame));
        ++datagram;
    }

    if (datagram != model.size()) {
        std::printf("FAIL %s: %zu datagrams, the model read %zu\n", name, datagram, model.size());
        return 1;
    }

    if (differences == 0) {
        std::printf("ok   %s: %zu datagrams\n", name, datagram);
    }

    return differences == 0 ? 0 : 1;
}

}

int main() {
    std::printf("== Miax.PearlEquities.DepthOfMarket.Mach.v1.3.d (advanced values)\n");
    int failures = 0;
    failures += check("AddOrderMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/AddOrderMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/AddOrderMessage.values");
    failures += check("DeleteOrderMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/DeleteOrderMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/DeleteOrderMessage.values");
    failures += check("ModifyOrderMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/ModifyOrderMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/ModifyOrderMessage.values");
    failures += check("OrderExecutionMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/OrderExecutionMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/OrderExecutionMessage.values");
    failures += check("SecurityTradingStatusNotificationMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/SecurityTradingStatusNotificationMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/SecurityTradingStatusNotificationMessage.values");
    failures += check("SystemTimeMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/SystemTimeMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/SystemTimeMessage.values");
    failures += check("TradeMessage", "Miax/PearlEquities.DepthOfMarket.Mach.v1.3.d/TradeMessage.pcap", "miax/pearlequities/depthofmarket/mach/v1.3.d/TradeMessage.values");
    return failures == 0 ? 0 : 1;
}
