# $(call write-inputs,<commands>) is the recipe of a file that lists what the prerequisites of a build do not show,
# such as the version of a compiler, its options and the names of the sources. The rule depends on FORCE. The file
# keeps its time while the list is the same, so a target that depends on it is built again only after a change.
define write-inputs
@mkdir -p $(@D)
@set -e; { $(1); } > $@.tmp; if cmp -s $@.tmp $@; then rm $@.tmp; else mv $@.tmp $@; fi
endef

.PHONY: FORCE
FORCE:

.DELETE_ON_ERROR:
