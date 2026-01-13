#include <print>
#include <string>

#include <inja/inja.hpp>
#include <argparse/argparse.hpp>

const std::optional<std::string> read_file(const std::string &path)
{
    size_t size;
    std::string ret;
    std::ifstream fl;

    fl.open(path, std::ios::in);

    if (!fl.is_open())
    {
        return std::nullopt;
    }

    fl.seekg(0, std::ios::end);

    size = fl.tellg();

    fl.seekg(0);

    ret.resize(size);

    fl.read(&ret[0], size);

    return ret;
}

bool render_template(const std::string &out, const std::string &tmplfl, const std::string &jsonfl)
{
    inja::json jsonobj;
    std::ofstream outfl;
    const std::optional<std::string> tmpl = read_file(tmplfl);
    const std::optional<std::string> json = read_file(jsonfl);

    if (!tmpl || !json)
    {
        return false;
    }

    try
    {
        jsonobj = inja::json::parse(*json);
    }
    catch (const inja::json::parse_error &err)
    {
        std::println("{}", err.what());
        return false;
    }

    outfl.open(out, std::ios::out);

    if (!outfl.is_open())
    {
        return false;
    }

    try
    {
        inja::render_to(outfl, *tmpl, jsonobj);
    }
    catch (const inja::RenderError &err)
    {
        std::println("{}", err.what());
        return false;
    }

    return true;
}

int main(int argc, char **argv)
{
    std::string json;
    std::string tmpl;
    std::string outp;

    argparse::ArgumentParser parser("mgc");

    parser.add_argument("-t", "--template")
        .help("Path to template file")
        .required()
        .store_into(tmpl);

    parser.add_argument("-j", "--json")
        .help("Path to json data file")
        .required()
        .store_into(json);

    parser.add_argument("-o", "--output")
        .help("Path to output file")
        .required()
        .store_into(outp);

    try
    {
        parser.parse_args(argc, argv);
    }
    catch (const std::exception &err)
    {
        std::println(stderr, "{}", err.what());
        std::println(stderr, "{}", parser.help().str());
        std::exit(1);
    }

    if (!render_template(outp, tmpl, json))
    {
        return 1;
    }

    return 0;
}
