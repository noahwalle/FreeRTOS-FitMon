#!/usr/bin/ruby

# Generate an FFF-based mock from a simple YAML description of the mock

#
#    Copyright (C) 2025  Allan McInnes and Harry Mander
#
#    This program is free software: you can redistribute it and/or modify
#    it under the terms of the GNU General Public License as published by
#    the Free Software Foundation, either version 3 of the License, or
#    (at your option) any later version.
#
#    This program is distributed in the hope that it will be useful,
#    but WITHOUT ANY WARRANTY; without even the implied warranty of
#    MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
#    GNU General Public License for more details.
#
#    You should have received a copy of the GNU General Public License
#    along with this program.  If not, see <https://www.gnu.org/licenses/>.
#

require "optparse"
require "pathname"
require "yaml"

VERSION = "1.1.0"

# ---- Helper functions

def valid_c_identifier?(ident)
    /\A[a-zA-Z_][a-zA-Z0-9_]*\z/ === ident
end

def parse_function_definition(args)
    abort_invalid = -> { abort "Invalid function/macro definition: #{args}" }

    args = if args.is_a? String
        args.split(",")
    elsif args.is_a? Array
        args
    else
        abort_invalid.call
    end

    args = args.map do |arg|
        arg = arg.strip
        abort_invalid.call if arg.empty?
        arg
    end
    abort_invalid.call if args.length < 2

    funcname = args[1]
    if !valid_c_identifier?(funcname)
        abort "Invalid function/macro name: #{funcname}"
    end

    {
        return_type: args[0],
        name: funcname,
        arguments: args[2..],
    }
end

def fff_fake_line(function, line_type, max_line_length = 80)
    args = []
    if function[:return_type] == "void"
        func_type = "VOID"
    else
        func_type = "VALUE"
        args.push function[:return_type]
    end
    args += [function[:name], *function[:arguments]]
    macro = "#{line_type}_FAKE_#{func_type}_FUNC"

    line_length = macro.length
    line_length += 3 # for parentheses and semicolon
    line_length += (args.length - 1) * 2 # for each ", "
    line_length += args.map(&:length).sum
    args = if line_length > max_line_length
        indent = " " * 4
        "\n#{indent}#{args.join(",\n#{indent}")}\n"
    else
        args.join(", ")
    end
    "#{macro}(#{args});"
end

def fff_fake_declaration(function) = fff_fake_line(function, "DECLARE")
def fff_fake_definition(function) = fff_fake_line(function, "DEFINE")

# ---- Mock generation

# Pull data from a YAML file, and generate corresponding
# .c and .h files.
# The YAML file should contain at least a mock_name and
# a list of functions to mock. Can also contain
# a list of #include files, a list of macros, and
# custom test to place in the .h or .c

cli_options = {}
parser = OptionParser.new do |parser|
    parser.banner = "Usage: ruby #{__FILE__} [OPTIONS] <your_mock_definition>.yaml"

    parser.on(
        "-c",
        "--implementation=PATH",
        "Destination path for C file; defaults to <mock_name>.c"
    ) do |path|
        cli_options[:implementation_path] = path
    end

    parser.on(
        "-h",
        "--header=PATH",
        "Destination path for header file; defaults to <mock_name>.h"
    ) do |path|
        cli_options[:header_path] = path
    end

    parser.on(
        "--include-guard=NAME",
        "Include guard; if not provided in 'include_guard' YAML property, " \
        "defaults to a name derived from 'mock_name'."
    ) do |val|
        cli_options[:include_guard] = val
    end

    parser.on("--help", "Show this help text and exit.") do
        puts parser
        exit
    end
end
parser.parse!
abort parser.help unless ARGV[0]

# Grab the YAML
puts "Generating mock from #{ARGV[0]}..."
$YAML_OPTS = YAML.load_file(ARGV[0])

def yaml_opt_array(key)
    if $YAML_OPTS.has_key? key
        val = $YAML_OPTS[key]
        abort "'#{key}' must be an array" unless val.is_a? Array
        val
    else
        []
    end
end

def yaml_opt_string(key)
    if $YAML_OPTS.has_key? key
        val = $YAML_OPTS[key]
        abort "'#{key}' must be a string" unless val.is_a? String
        val
    else
        nil
    end
end

def yaml_opt_array_or_string(key)
    if $YAML_OPTS.has_key? key
        val = $YAML_OPTS[key]
        if !(val.is_a?(Array) || val.is_a?(String))
            abort "'#{key}' must be an array or string"
        end
        if val.is_a? String then [val] else val end
    else
        []
    end
end

mock_name = $YAML_OPTS["mock_name"] or abort "'mock_name' property is required!"
abort "'mock_name' must be a string" unless mock_name.is_a? String
abort "'mock_name' must be a valid C identifier name" unless valid_c_identifier? mock_name

header_file = cli_options[:header_path] || "#{mock_name}.h"
implementation_file = cli_options[:implementation_path] || "#{mock_name}.c"
include_guard =
    cli_options[:include_guard] ||
    yaml_opt_string("include_guard") ||
    "#{mock_name.upcase}_H_"
unless valid_c_identifier? include_guard
    abort "Invalid include guard: #{include_guard}"
end

functions_and_macros = yaml_opt_array("functions").collect(&method(:parse_function_definition))
macros = yaml_opt_array("macros").collect(&method(:parse_function_definition))
functions_and_macros += macros

includes = ["fff.h", *yaml_opt_array("includes")].map do |inc|
    abort "'includes' must be an array of strings" unless inc.is_a? String
    inc.start_with?("<") ? inc : "\"#{inc}\""
end

custom_header_text = yaml_opt_array_or_string "custom_header_text"
custom_implementation_text = yaml_opt_array_or_string "custom_implementation_text"

HEADER_COMMENT = "// Generated by #{Pathname.new(__FILE__).basename} #{VERSION}"

File.open(header_file, 'w') do |f|
    f.puts <<~EOF
    #{HEADER_COMMENT}

    #ifndef #{include_guard}
    #define #{include_guard}

    EOF

    includes.each { |inc| f.puts "#include #{inc}" }

    if custom_header_text.length > 0
        f.puts "\n// Custom text"
        f.puts custom_header_text.join "\n"
    end

    if macros.length > 0
        f.puts "\n"
        f.puts <<~EOF
        /*
         * Undefine any macros so they can be replaced with fakes.
         * To make this work as intended you'll need to add the following preprocessor
         * directives to the module being mocked:
         *
         *   #ifdef UNIT_TEST
         *   #include "#{header_file}"
         *   #endif
         */
        EOF
        f.puts macros.collect {|macro| "#undef #{macro[:name]}"}.join "\n"
    end

    if functions_and_macros.length > 0
        f.puts "\n// Create a list of fakes that FUNC can be mapped across"
        f.puts "#define FFF_#{mock_name.upcase}_LIST(FUNC) \\"
        f.puts functions_and_macros
            .collect { |function| "    FUNC(#{function[:name]})" }
            .join " \\\n"

        f.puts "\n// Declare the fakes"
        f.puts functions_and_macros.map(&method(:fff_fake_declaration)).join("\n")
    end

    f.puts "\n#endif // #{include_guard}"
end

File.open(implementation_file, 'w') do |f|
    f.puts HEADER_COMMENT

    header_file_relative = Pathname.new(header_file)
        .relative_path_from(Pathname.new(implementation_file).parent)
        .to_s
    f.puts "#include \"#{header_file_relative}\""

    if custom_implementation_text.length > 0
        f.puts "\n// Custom text"
        f.puts custom_implementation_text.join "\n"
    end

    if functions_and_macros.length > 0
        f.puts "\n// Define the fakes"
        f.puts functions_and_macros.map(&method(:fff_fake_definition)).join("\n")
    end
end

puts "Generated #{header_file} and #{implementation_file}"
