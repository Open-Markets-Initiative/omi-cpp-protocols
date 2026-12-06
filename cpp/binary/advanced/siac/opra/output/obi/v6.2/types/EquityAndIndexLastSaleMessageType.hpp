// Siac.Opra.Output.Obi.v6.2: types/EquityAndIndexLastSaleMessageType.hpp
#pragma once

#include <cstddef>
#include <algorithm>
#include <array>
#include <optional>
#include <string_view>
#include "../cache/Required.hpp"

namespace siac::opra::output::obi::v6_2 {

// equity_and_index_last_sale_message_type
struct equity_and_index_last_sale_message_type {

    enum class enum_type : char {
        canc = 'A',
        oseq = 'B',
        cncl = 'C',
        late = 'D',
        cnco = 'E',
        open = 'F',
        cnol = 'G',
        opnl = 'H',
        auto_value = 'I',
        reop = 'J',
        isoi = 'S',
        slan = 'a',
        slai = 'b',
        slcn = 'c',
        scli = 'd',
        slft = 'e',
        mlet = 'f',
        mlat = 'g',
        mlct = 'h',
        mlft = 'i',
        mesl = 'j',
        tlat = 'k',
        masl = 'l',
        mfsl = 'm',
        tlet = 'n',
        tlct = 'o',
        tlft = 'p',
        tesl = 'q',
        tasl = 'r',
        tfsl = 's',
        cbmo = 't',
        mctp = 'u',
        exht = 'v'
    };

    static constexpr std::array<std::pair<std::string_view, enum_type>, 33> from_string_map = {{
        {"Auto", enum_type::auto_value},
        {"Canc", enum_type::canc},
        {"Cbmo", enum_type::cbmo},
        {"Cncl", enum_type::cncl},
        {"Cnco", enum_type::cnco},
        {"Cnol", enum_type::cnol},
        {"Exht", enum_type::exht},
        {"Isoi", enum_type::isoi},
        {"Late", enum_type::late},
        {"Masl", enum_type::masl},
        {"Mctp", enum_type::mctp},
        {"Mesl", enum_type::mesl},
        {"Mfsl", enum_type::mfsl},
        {"Mlat", enum_type::mlat},
        {"Mlct", enum_type::mlct},
        {"Mlet", enum_type::mlet},
        {"Mlft", enum_type::mlft},
        {"Open", enum_type::open},
        {"Opnl", enum_type::opnl},
        {"Oseq", enum_type::oseq},
        {"Reop", enum_type::reop},
        {"Scli", enum_type::scli},
        {"Slai", enum_type::slai},
        {"Slan", enum_type::slan},
        {"Slcn", enum_type::slcn},
        {"Slft", enum_type::slft},
        {"Tasl", enum_type::tasl},
        {"Tesl", enum_type::tesl},
        {"Tfsl", enum_type::tfsl},
        {"Tlat", enum_type::tlat},
        {"Tlct", enum_type::tlct},
        {"Tlet", enum_type::tlet},
        {"Tlft", enum_type::tlft}
    }};

    static constexpr std::string_view to_string(enum_type value) {
        switch (value) {
            case enum_type::canc: return "Canc";
            case enum_type::oseq: return "Oseq";
            case enum_type::cncl: return "Cncl";
            case enum_type::late: return "Late";
            case enum_type::cnco: return "Cnco";
            case enum_type::open: return "Open";
            case enum_type::cnol: return "Cnol";
            case enum_type::opnl: return "Opnl";
            case enum_type::auto_value: return "Auto";
            case enum_type::reop: return "Reop";
            case enum_type::isoi: return "Isoi";
            case enum_type::slan: return "Slan";
            case enum_type::slai: return "Slai";
            case enum_type::slcn: return "Slcn";
            case enum_type::scli: return "Scli";
            case enum_type::slft: return "Slft";
            case enum_type::mlet: return "Mlet";
            case enum_type::mlat: return "Mlat";
            case enum_type::mlct: return "Mlct";
            case enum_type::mlft: return "Mlft";
            case enum_type::mesl: return "Mesl";
            case enum_type::tlat: return "Tlat";
            case enum_type::masl: return "Masl";
            case enum_type::mfsl: return "Mfsl";
            case enum_type::tlet: return "Tlet";
            case enum_type::tlct: return "Tlct";
            case enum_type::tlft: return "Tlft";
            case enum_type::tesl: return "Tesl";
            case enum_type::tasl: return "Tasl";
            case enum_type::tfsl: return "Tfsl";
            case enum_type::cbmo: return "Cbmo";
            case enum_type::mctp: return "Mctp";
            case enum_type::exht: return "Exht";
            default: return "unknown";
        }
    }

    static constexpr std::optional<enum_type> from_string(std::string_view str) {
        auto it = std::lower_bound(
            from_string_map.begin(),
            from_string_map.end(),
            str,
            [](const auto& pair, std::string_view s) { return pair.first < s; }
        );
        if (it != from_string_map.end() && it->first == str) {
            return it->second;
        }
        return std::nullopt;
    }

    static constexpr const char* name = "equity_and_index_last_sale_message_type";
    static constexpr std::size_t size = 1;
    static constexpr bool is_optional = false;

    using result_type = required<equity_and_index_last_sale_message_type::enum_type>;
    using storage_type = result_type;

    constexpr equity_and_index_last_sale_message_type()
     : value{ enum_type{} } {}

    constexpr equity_and_index_last_sale_message_type(enum_type v)
     : value{ v } {}

    [[nodiscard]] constexpr result_type get() const {
        return result_type{value};
    }

    constexpr void set(enum_type v) {
        value = v;
    }

    constexpr void set(result_type value) {
        if (value.has_value())
            set(value.value());
        else
            set(enum_type::exht);
    }

  protected:
    enum_type value;
};
}
