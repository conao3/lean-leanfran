# frozen_string_literal: true

require 'digest/sha2'

module Leanfran
  module Embed
    NAME = /\A[a-z][a-z0-9]*(?:_[a-z0-9]+)*\z/

    def self.target(file, hash)
      File.open(file, 'rb') do |io|
        2.times { io.gets }
        io.gets&.match(/\A# leanfran block #{hash} ([A-Z]\w*(?:::[A-Z]\w*)*)\n\z/)&.[](1)
      end
    rescue Errno::ENOENT
      nil
    end

    def self.sync(dir)
      args = ['--lang', 'ruby', 'sync', '--dir', dir]
      cli = ENV.fetch('LEANFRAN_CLI', 'leanfran')
      return if system({ 'LEANFRAN_SYNC_MODELS' => '0', 'LEANFRAN_AUTO_SYNC' => '0' }, cli, *args)

      raise StaleError, "leanfran: leanfran #{args.join(' ')} failed (exit #{Process.last_status.exitstatus})"
    end
  end

  def self.lean(name, source)
    raise ArgumentError, 'invalid Lean block name' unless Embed::NAME.match?(name)

    caller = caller_locations(1, 1).first
    dir = File.dirname(caller.absolute_path || File.expand_path(caller.path))
    file = File.join(dir, '_lean', "#{name}.rb")
    hash = Digest::SHA256.hexdigest(source)
    target = Embed.target(file, hash)
    if !target && ENV['LEANFRAN_AUTO_SYNC'] == '1'
      Embed.sync(dir)
      target = Embed.target(file, hash)
    end
    raise StaleError, "leanfran: the Lean block #{name} is out of date; run 'leanfran --lang ruby sync'" unless target

    require file
    Object.const_get(target, false)
  end
end
