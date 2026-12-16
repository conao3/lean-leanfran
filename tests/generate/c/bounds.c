#include "contract.h"
#include <assert.h>
#include <string.h>

int main(void) {
    lf_error err = {0};
    assert(contract_init(&err) == LF_OK);
    const unsigned indices[] = {0, 255, 256};
    for (size_t i = 0; i < sizeof indices / sizeof *indices; ++i) {
        unsigned n = indices[i];
        contract_fin_256 value = lf_nat_from_u64(n);
        assert(contract_fin_256_valid(&value, &err) == (n < 256));
        contract_fin_256_free(&value);
        lf_error_clear(&err);
    }
    const char *cases[] = {
        "{\"count\":1,\"label\":\"\"}", "{\"count\":7,\"label\":\"猫猫猫\"}",
        "{\"count\":0,\"label\":\"\"}", "{\"count\":8,\"label\":\"\"}",
        "{\"count\":4,\"label\":\"\"}", "{\"count\":1,\"label\":\"abcd\"}"};
    for (size_t i = 0; i < sizeof cases / sizeof *cases; ++i) {
        contract_contract_ticket ticket;
        lf_status status = contract_contract_ticket_from_json(
            cases[i], strlen(cases[i]), &ticket, &err);
        assert(status == (i < 2 ? LF_OK : LF_INVALID));
        if (status == LF_OK)
            contract_contract_ticket_free(&ticket);
        lf_error_clear(&err);
    }
}
