# frozen_string_literal: true

require_relative 'lib/leanfran/version'

Gem::Specification.new do |spec|
  spec.name = 'leanfran'
  spec.version = Leanfran::VERSION
  spec.authors = ['conao3']
  spec.summary = 'Runtime and verification tools for Lean programs compiled to Ruby'
  spec.license = 'Apache-2.0'
  spec.required_ruby_version = '>= 3.4'
  spec.files = Dir['lib/**/*'].select { |path| File.file?(path) } + %w[README.md LICENSE]

  repo = 'https://github.com/conao3/lean-leanfran'
  spec.homepage = "#{repo}/tree/master/langs/Ruby"
  spec.metadata = {
    'homepage_uri' => spec.homepage,
    'source_code_uri' => "#{repo}/tree/v#{spec.version}/langs/Ruby",
    'changelog_uri' => "#{repo}/releases",
    'bug_tracker_uri' => "#{repo}/issues",
    'rubygems_mfa_required' => 'true'
  }
end
