# frozen_string_literal: true

require_relative '../leanfran'

module Leanfran
  module CLI
    class ContentError < StandardError; end

    VERSIONS = {
      'LEANFRAN_VERSION' => ['release', VERSION],
      'LEANFRAN_GENERATOR_VERSION' => ['generator', GENERATOR_VERSION],
      'LEANFRAN_LEAN_VERSION' => ['Lean', LEAN_VERSION]
    }.freeze

    def self.error(code, message)
      warn "leanfran: #{message}"
      code
    end

    def self.run(args)
      cmd, *options = args
      return puts(VERSION) || 0 if cmd == '--version'

      if !cmd || %w[-h --help].include?(cmd)
        (cmd ? $stdout : $stderr).puts 'usage: leanfran-ruby <command>'
        return cmd ? 0 : 252
      end
      if %w[sync check status].include?(cmd)
        return error(255,
                     "the leanfran compiler that ran this module tool is older than leanfran-ruby #{VERSION}; upgrade")
      end
      return error(252, "unknown command '#{cmd}'") unless %w[scan translate].include?(cmd)
      return puts("usage: leanfran-ruby #{cmd}") || 0 if [%w[-h], %w[--help]].include?(options)

      VERSIONS.each do |key, (label, expected)|
        value = ENV.fetch(key, nil)
        return error(255, 'run leanfran --lang ruby sync, check or status in the Ruby project') unless value
        next if value == expected

        return error(255, "compiler #{label} version #{value.inspect}, expected #{expected}; upgrade")
      end
      return error(252, "unknown option '#{options.first}' for #{cmd}") unless options.empty?

      input = RT::Json.parse($stdin.read)
      unless input.is_a?(Hash) && input['root'].is_a?(String)
        return error(252, "the input of #{cmd} must be an object with the string \"root\"")
      end
      return error(252, 'expected format 1') unless input['format'] == 1
      return error(254, "not a directory: #{input['root']}") unless File.directory?(input['root'])

      if cmd == 'scan'
        require_relative 'cli/scan'
        result = Scan.new(input).run
      else
        require_relative 'cli/translate'
        result = Translate.new(input).run
      end
      puts RT::Json.write(result)
      0
    rescue ValidationError => e
      error(252, "the input of #{cmd} is not JSON: #{e.message}")
    rescue ContentError => e
      warn e.message
      254
    rescue LoadError, SyntaxError, StandardError => e
      error(255, e.message)
    end
  end
end
