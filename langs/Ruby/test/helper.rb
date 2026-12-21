# frozen_string_literal: true

require_relative '../test-out/vectors'
require_relative '../test-out/methods'

RT = Leanfran::RT

def invoke(name, *)
  M_l_LeanRubyTest_Vectors.public_send(METHODS.fetch(name), *)
end
