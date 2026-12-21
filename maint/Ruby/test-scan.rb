# frozen_string_literal: true

require 'tmpdir'
require 'leanfran'
raise if defined?(Leanfran::CLI) || defined?(Prism)

require 'leanfran/cli'
require 'leanfran/cli/scan'

def scan
  Leanfran::CLI::Scan.new('root' => Dir.pwd).run[:blocks]
end

def reject(source)
  File.binwrite('bad.rb', source)
  scan
  raise "accepted #{source.inspect}"
rescue Leanfran::CLI::ContentError => e
  raise unless e.message.match?(/\Abad.rb:\d+:\d+: error:/)
end

Dir.mktmpdir do |dir|
  Dir.chdir(dir) do
    Dir.mkdir('lib')
    raw = <<~'RUBY'
      ::Leanfran.lean("facts", <<~'LEAN')
        -- 😀 é #{literal} \n \\

          def two := 2
      LEAN
    RUBY
    File.binwrite('lib/a.rb', raw.gsub('  ', "\t").gsub("\n", "\r\n"))
    File.write('a.rb', <<~'RUBY')
      Leanfran.lean('app', <<~'LEAN')
        import LeanRubyEmbed.lib.facts
        import LeanRubyModels
      LEAN
      Leanfran.lean('other', 'a😀é\\b\'c')
    RUBY
    app, other, facts = scan
    text = <<~'LEAN'
      -- 😀 é #{literal} \n \\

    LEAN
    raise unless facts[:text] == text + "\tdef two := 2\n"
    raise unless facts[:map] == [[0, 2, 2], [text.bytesize - 1, 3, 1], [text.bytesize, 4, 2],
                                 [facts[:text].bytesize, 5, 1]]
    raise unless facts[:job][:block_hash] == Digest::SHA256.hexdigest(facts[:text])
    raise unless other[:text] == "a😀é\\b'c"
    raise unless other[:map] == [[0, 5, 25], [9, 5, 31], [11, 5, 34]]
    raise unless app[:needs_models] && app[:functions] == [] && app[:uses] == ['lib.facts']
    raise unless app[:job][:block_requires] == ['../lib/_lean/facts.rb']

    reject(%q{Leanfran.lean(name, 'def a := 1')})
    reject(%q{Leanfran.lean("a", source)})
    reject(%q{Leanfran.lean("a", "#{source}")})
    reject(%q{Leanfran.lean("app", 'duplicate')})
    reject("# encoding: US-ASCII\n")
    reject("\xff")
  end
end
puts 'test-scan.rb: passed'
